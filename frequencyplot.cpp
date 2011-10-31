#include "frequencyplot.h"
#include <QGraphicsLineItem>
#include "plotpoint.h"

FrequencyPlot::FrequencyPlot(QWidget *parent) :
    QGraphicsView(parent)
{
	m_sc = new QGraphicsScene (0, 0, 400, 200, this);
	setRenderHints (QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 6.0, m_sc->width (), m_sc->height () / 6.0), QPen (Qt::gray));
	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 3.0, m_sc->width (), m_sc->height () / 3.0), QPen (Qt::gray));
	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 2.0, m_sc->width (), m_sc->height () / 2.0), QPen (Qt::gray));
	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 1.2, m_sc->width (), m_sc->height () / 1.2), QPen (Qt::gray));
	m_lines << m_sc->addLine (QLineF (0, m_sc->height () / 1.5, m_sc->width (), m_sc->height () / 1.5), QPen (Qt::gray));

	setScene(m_sc);
	setHorizontalScrollBarPolicy (Qt::ScrollBarAlwaysOff);
	setVerticalScrollBarPolicy (Qt::ScrollBarAlwaysOff);

	PlotPoint *p = new PlotPoint(m_sc);
}

void FrequencyPlot::resizeEvent(QResizeEvent *event)
{
	m_sc->setSceneRect(0, 0, event->size().width(), event->size().height());
	m_lines[0]->setLine(0, m_sc->height () / 6.0, m_sc->width (), m_sc->height () / 6.0);
	m_lines[1]->setLine(0, m_sc->height () / 3.0, m_sc->width (), m_sc->height () / 3.0);
	m_lines[2]->setLine(0, m_sc->height () / 2.0, m_sc->width (), m_sc->height () / 2.0);
	m_lines[3]->setLine(0, m_sc->height () / 1.5, m_sc->width (), m_sc->height () / 1.5);
	m_lines[4]->setLine(0, m_sc->height () / 1.2, m_sc->width (), m_sc->height () / 1.2);
}
