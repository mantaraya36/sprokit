#include "plotpoint.h"
#include <QDebug>
#include <QGraphicsSceneMouseEvent>
#include <QFont>

PlotPoint::PlotPoint(QGraphicsScene *parent) :
	QGraphicsRectItem(0,0, 200, 0.1)
{
	parent->addItem(this);
	m_previous = NULL;
	m_next = NULL;
	m_text = parent->addText ("0.0 dB");
	m_text->hide();

	m_text->scale(35, -0.01);
	m_xOffset = m_yOffset = 0;
	setPos(0,0);
	setAcceptsHoverEvents(true);
	m_line = new QGraphicsLineItem(this, scene());
	m_line->setEnabled(false);
	m_line->hide();
}

void PlotPoint::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
	m_moving = true;
	m_text->show();
	m_text->setPos(scenePos().x(), scenePos().y() + 10);
	m_xOffset = event->scenePos().x() - scenePos().x();
	m_yOffset =  event->scenePos().y() - scenePos().y();
}

void PlotPoint::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
	Q_UNUSED(event);
	m_moving = false;
	m_text->hide();
}

void PlotPoint::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
	if (m_moving) {
		double newX = event->scenePos().x() - m_xOffset;
		double newY = event->scenePos().y() - m_yOffset;
		if (!m_previous) {
			newX = - (rect().width()/2); // no previous point, so this sticks to the left edge
		} else {
			if (newX <= m_previous->x()) {
				newX = m_previous->x(); // shoudln't move beyond the point to the left
			}
		}
		if (!m_next) {
			newX = scene()->width() - (rect().width()/2); // no next point, so this sticks to the right edge
		} else {
			if (newX >= m_next->x()) {
				newX = m_next->x(); // shoudln't move beyond the point to the right
			}

		}
		// Limit points to scene boundaries
		if (newX > scene()->width() - rect().width()) {
			newX = scene()->width() - rect().width();
		} else if (newX < 0) {
			newX = 0;
		}
		if (newY > scene()->height() - rect().height()) {
			newY = scene()->height() - rect().height();
		} else if (newY < 0) {
			newY = 0;
		}

		setPos(newX, newY);
		double dispPosX, dispPosY;
		if (newX > scene()->width()/2) {
			dispPosX = scenePos().x() - 4000;
		} else {
			//	PlotPoint::mouseReleaseEvent(event);
			dispPosX = scenePos().x() + 200;
		}
		if (newY > scene()->height()/2) {
			dispPosY = scenePos().y() + 0.1;
		} else {
			dispPosY = scenePos().y() + 0.3;
		}

		m_text->setPlainText(QString("%1Hz, %2").arg(newX).arg(newY, 0, 'g', 2));
		m_text->setPos(dispPosX, dispPosY);
		if (m_previous) {
			m_previous->refresh();
		}
		if (m_next) {
			m_next->refresh();
		}
		refresh();
	}
//	PlotPoint::mouseMoveEvent(event);
}

void PlotPoint::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
	Q_UNUSED(event);
	qDebug() << "PlotPoint::hoverEnterEvent " << pos().x();
	m_text->show();
	m_text->setPos(pos().x(), pos().y() + 10);
}

void PlotPoint::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
	Q_UNUSED(event);
	qDebug() << "PlotPoint::hoverLeaveEvent " << pos().x();
	m_text->hide();
}

void PlotPoint::setNext(PlotPoint *r)
{
	m_next = r;
	if (m_next) {
		m_line->show();
		if (!m_next->getNext()) {
			m_next->setX(scene()->width() - (rect().width()/2));
		}
		m_next->setPrevious(this);
		m_next->refresh();
		refresh();
	} else {
		Q_ASSERT(m_previous);
		m_line->hide();
	}
}

void PlotPoint::setPrevious(PlotPoint *l)
{
	m_previous = l;
}

void PlotPoint::refresh()
{
	if (m_next) {
		m_line->setLine(rect().width()/2,
						rect().height()/2,
						m_next->pos().x() - pos().x() + (rect().width()/2),
						m_next->pos().y() - pos().y() + (rect().height()/2));
	}
}
