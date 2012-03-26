#include "frequencyplot.h"
#include <QGraphicsLineItem>
#include <QtDebug>
#include <cmath>

FrequencyPlot::FrequencyPlot(QWidget *parent) :
    QGraphicsView(parent)
{
	m_sc = new QGraphicsScene (0, 0, 400, 200, this);
	setRenderHints (QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

//	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 6.0, m_sc->width (), m_sc->height () / 6.0), QPen (Qt::gray));
//	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 3.0, m_sc->width (), m_sc->height () / 3.0), QPen (Qt::gray));
//	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 2.0, m_sc->width (), m_sc->height () / 2.0), QPen (Qt::gray));
//	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 1.2, m_sc->width (), m_sc->height () / 1.2), QPen (Qt::gray));
//	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 1.5, m_sc->width (), m_sc->height () / 1.5), QPen (Qt::gray));

	setScene(m_sc);
	setHorizontalScrollBarPolicy (Qt::ScrollBarAlwaysOff);
	setVerticalScrollBarPolicy (Qt::ScrollBarAlwaysOff);
	m_xMax = 22050;
	m_xMin = 0.0;
	m_yMax = 1.0;
	m_yMin = 0.0;
	m_sc->setSceneRect(m_xMin, m_yMin, fabs(m_xMax-m_xMin), fabs(m_yMin-m_yMax));

	fitInView(m_xMin, m_yMin, fabs(m_xMax-m_xMin), fabs(m_yMin-m_yMax));
	scale(1, -1); // Be careful, this reversed the scene just before painting!
	m_firstPoint = new PlotPoint(m_sc);
	PlotPoint *p = m_firstPoint;
	for (int i = 0; i < 5; i++) {
		p->setNext(new PlotPoint(m_sc));
		p->setAcceptHoverEvents(true);
		p = p->getNext();
	}
}

void FrequencyPlot::resizeEvent(QResizeEvent *event)
{
	Q_UNUSED(event);
//	m_sc->setSceneRect(0, 0, event->size().width(), event->size().height());
//	m_lines[0]->setLine(0, m_sc->height () / 6.0, m_sc->width (), m_sc->height () / 6.0);
//	m_lines[1]->setLine(0, m_sc->height () / 3.0, m_sc->width (), m_sc->height () / 3.0);
//	m_lines[2]->setLine(0, m_sc->height () / 2.0, m_sc->width (), m_sc->height () / 2.0);
//	m_lines[3]->setLine(0, m_sc->height () / 1.5, m_sc->width (), m_sc->height () / 1.5);
//	m_lines[4]->setLine(0, m_sc->height () / 1.2, m_sc->width (), m_sc->height () / 1.2);}
	double pointWidth = m_firstPoint->rect().width();
	double pointHeight = m_firstPoint->rect().height();
	m_sc->setSceneRect(m_xMin, m_yMin, fabs(m_xMax-m_xMin) + pointWidth, fabs(m_yMin-m_yMax) + pointHeight);
	fitInView(m_xMin, m_yMin, fabs(m_xMax-m_xMin) + pointWidth, fabs(m_yMin-m_yMax) + pointHeight);
}

QList<QPointF> FrequencyPlot::getPoints()
{
	QList<QPointF> points;
	PlotPoint *p = m_firstPoint;
	while (p) {
		points << p->pos();
		p = p->getNext();
	}
	return points;
}

void FrequencyPlot::setXMin(double val)
{
	m_xMin = val;
}

void FrequencyPlot::setPoints(QList<QPointF> points)
{
	if (points.size() < 2) {
		qDebug() << "FrequencyPlot::setPoints insufficient number of points.";
		return;
	}
	clearPoints();
	m_firstPoint = new PlotPoint(m_sc);
	PlotPoint *p = m_firstPoint;
	p->setPos(points[0]);
	for (int i = 1; i < points.size(); i++) {
		p->setNext(new PlotPoint(m_sc));
		p = p->getNext();
		p->setPos(points[i]);
		p->refresh();
	}
	p = m_firstPoint;
	while (p) { // must refresh manually because creation occurs in the "wrong" order
		p->refresh();
		p = p->getNext();
	}
}

void FrequencyPlot::clearPoints()
{
	PlotPoint *p = m_firstPoint;
	while (p) {
		m_sc->removeItem(p);
		PlotPoint *oldp = p;
		p = p->getNext();
		delete oldp;
	}
	m_firstPoint = NULL;
}
