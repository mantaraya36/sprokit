#include "plotpoint.h"

PlotPoint::PlotPoint(QGraphicsScene *parent) :
	QGraphicsRectItem(parent), QGraphicsRectItem(0,0, 20, 20)
{
	parent->addItem(this);
	m_left = NULL;
	m_right = NULL;
	m_text = scene->addText ("0.0 dB");
	m_text->hide ();
}

void PlotPoint::mousePressEvent(QGraphicsSceneMouseEvent *)
{
	m_moving = true;
	m_text->show();
	m_text->setPos(pos().x(), pos().y() + 10);
}
