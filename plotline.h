#ifndef PLOTLINE_H
#define PLOTLINE_H

#include <QGraphicsScene>
#include <QGraphicsLineItem>

class PlotLine : public QGraphicsLineItem
{
public:
	explicit PlotLine(QGraphicsScene *parent = 0);
	
signals:
	
public slots:

protected:
	//	virtual void mousePressEvent (QGraphicsSceneMouseEvent *event);
	//	virtual void mouseMoveEvent (QGraphicsSceneMouseEvent *event);
};

#endif // PLOTLINE_H
