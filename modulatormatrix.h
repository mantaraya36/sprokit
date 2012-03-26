#ifndef MODULATORMATRIX_H
#define MODULATORMATRIX_H

#include <QWidget>
#include <QVector>
#include <QDeclarativeView>
#include <QDeclarativeItem>
#include <QDeclarativeComponent>

#include "topology.h"

class ModulatorMatrix : public QWidget
{
	Q_OBJECT
public:
	explicit ModulatorMatrix(QWidget *parent = 0);
	~ModulatorMatrix();

	std::vector<std::vector<double> > getModulationMatrix();

	void setSpeakerTopology(Topology &t);

signals:
	
public slots:

private:
	QDeclarativeView m_speakerLayout;
	QVector<QDeclarativeItem *> m_speakers;
	QVector<QDeclarativeItem *> m_modulators;
	QDeclarativeComponent *m_speakerComponent;
	QDeclarativeComponent *m_modComponent;

	double calculateDistance(QGraphicsObject *spkrObj, QGraphicsObject *modObj);

};

#endif // MODULATORMATRIX_H
