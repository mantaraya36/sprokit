#include "plotpoint.h"
#include <QDebug>
#include <QGraphicsSceneMouseEvent>

PlotPoint::PlotPoint(QGraphicsScene *parent) :
	QGraphicsRectItem(0,0, 10, 10)
{
	parent->addItem(this);
	m_left = NULL;
	m_right = NULL;
	m_text = parent->addText ("0.0 dB");
	m_text->hide ();
	m_xOffset = m_yOffset = 0;
}

void PlotPoint::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
	m_moving = true;
	m_text->show();
	m_text->setPos(pos().x(), pos().y() + 10);
	m_xOffset = event->pos().x();
	m_yOffset = event->pos().y();
//	PlotPoint::mousePressEvent(event);
}

void PlotPoint::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
	m_moving = false;
	m_text->hide();
//	PlotPoint::mouseReleaseEvent(event);
}

void PlotPoint::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
	if (m_moving) {
		setPos(event->scenePos().x() - m_xOffset, event->scenePos().y() - m_yOffset);
		m_text->setPlainText(QString("%1, %2").arg(event->scenePos().x()/scene()->width()).arg
												   (event->scenePos().y()/scene()->height() ));
		m_text->setPos(pos().x(), pos().y() + 10);
	}
//	PlotPoint::mouseMoveEvent(event);
}

void PlotPoint::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
	m_text->show();
	m_text->setPos(pos().x(), pos().y() + 10);
//	PlotPoint::hoverEnterEvent(event);
}

void PlotPoint::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
	m_text->hide();
//	PlotPoint::hoverLeaveEvent(event);
}

