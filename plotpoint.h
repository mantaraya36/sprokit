#ifndef PLOTPOINT_H
#define PLOTPOINT_H

#include <QGraphicsRectItem>
#include <QGraphicsScene>

class PlotPoint : public QGraphicsRectItem
{
public:
	explicit PlotPoint(QGraphicsScene *parent = 0);

	void setNext(PlotPoint *r);
	void setPrevious(PlotPoint *l);
	PlotPoint *getNext() {return m_next;}

signals:

public slots:
	void refresh();

protected:
	virtual void mousePressEvent (QGraphicsSceneMouseEvent *event);
	virtual void mouseReleaseEvent (QGraphicsSceneMouseEvent *event);
	virtual void mouseMoveEvent (QGraphicsSceneMouseEvent *event);
	virtual void hoverEnterEvent (QGraphicsSceneHoverEvent *event);
	virtual void hoverLeaveEvent (QGraphicsSceneHoverEvent *event);

private:
	// During movement
	bool m_moving;
	double m_yOffset, m_xOffset;

	PlotPoint *m_next;
	PlotPoint *m_previous;
	QGraphicsTextItem *m_text;
	QGraphicsLineItem *m_line;
};

#endif // PLOTPOINT_H
