#include "modulatormatrix.h"
//#include <QGraphicsObject>
#include <cmath>
#include <QDebug>
#include <QGridLayout>

ModulatorMatrix::ModulatorMatrix(QWidget *parent) :
    QWidget(parent)
{
	m_speakerLayout.setSource(QUrl("qrc:/qml/desktop/SpeakerCanvas.qml"));
	m_speakerLayout.show();
//	QObject *object = m_speakerLayout.rootObject();
	QDeclarativeEngine *engine = m_speakerLayout.engine();
	m_speakerComponent = new QDeclarativeComponent(engine, QUrl("qrc:/qml/desktop/Speaker.qml"));
	m_modComponent = new QDeclarativeComponent(engine, QUrl("qrc:/qml/desktop/ModulatorStream.qml"));
	QGridLayout l;
	l.addWidget(&m_speakerLayout,1,0);
	setLayout(&l);
}

ModulatorMatrix::~ModulatorMatrix()
{
	delete m_speakerComponent;
	delete m_modComponent;
}

std::vector<std::vector<double> > ModulatorMatrix::getModulationMatrix()
{
	std::vector<std::vector<double> > matrix;
	foreach(QGraphicsObject *spkrObj, m_speakers) {
		std::vector<double> speakerVector;
		speakerVector.resize(m_speakers.size() + 1, 0);
		foreach (QGraphicsObject *modObj, m_modulators) {
			double distance = calculateDistance(spkrObj, modObj);
			if (distance <= 1) {
				int index = modObj->property("modulatorIndex").toInt();
				speakerVector.at(index) += 1 - distance;
			}
		}
		matrix.push_back(speakerVector);
	}
	return matrix;
}

void ModulatorMatrix::setSpeakerTopology(Topology &t)
{
	foreach (QDeclarativeItem *spkrObj, m_speakers) {
		delete spkrObj;
	}
	m_speakers.clear();
	foreach (QDeclarativeItem *modObj, m_modulators) {
		delete modObj;
	}
	m_modulators.clear();
	std::vector<Speaker> speakers = t.getSpeakers();
	foreach(Speaker s, speakers) {
		QDeclarativeItem *newSpeaker = qobject_cast<QDeclarativeItem*>(m_speakerComponent->create());
		newSpeaker->setParentItem(qobject_cast<QDeclarativeItem*>(m_speakerLayout.rootObject()));
		newSpeaker->setProperty("index", s.index);
		int centerX = 0.5 * (m_speakerLayout.property("width").toInt() - newSpeaker->property("width").toInt());
		int centerY = 0.5 * (m_speakerLayout.property("height").toInt() - newSpeaker->property("height").toInt());
		int newX = centerX * (1 + (0.6 * s.distance * sin((180 - s.azimuth) * 2 * M_PI/360)));
		int newY = centerY * (1 + (0.6 * s.distance * cos((180 - s.azimuth) * 2 * M_PI/360)));
		// TODO use elevation
		newSpeaker->setProperty("index", s.index);
		newSpeaker->setProperty("x", newX);
		newSpeaker->setProperty("y", newY);
		newSpeaker->setProperty("speakerName", QString::number(s.index + 1));
//		myItem->setProperty("index", s.name);
		m_speakers.append(newSpeaker);
		QDeclarativeItem *newMod = qobject_cast<QDeclarativeItem*>(m_modComponent->create());
		newMod->setParentItem(qobject_cast<QDeclarativeItem*>(m_speakerLayout.rootObject()));
		newMod->setProperty("x", newX);
		newMod->setProperty("y", newY);
		newMod->setProperty("modulatorName", QString::number(s.index + 1));
		m_modulators.append(newMod);
	}
}

double ModulatorMatrix::calculateDistance(QGraphicsObject *spkrObj, QGraphicsObject *modObj)
{
	int speakerX = spkrObj->property("x").toInt();
	int speakerY = spkrObj->property("y").toInt();
	int modX = modObj->property("x").toInt();
	int modY = modObj->property("y").toInt();
	int modRadius = modObj->property("width").toInt()/2;

	double distance = sqrt(pow(speakerX - modX, 2) + pow(speakerY - modY, 2)) / modRadius;
	return distance;
}
