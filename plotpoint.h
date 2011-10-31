#ifndef PLOTPOINT_H
#define PLOTPOINT_H

#include <QGraphicsRectItem>
#include <QGraphicsScene>

class PlotPoint : public QGraphicsRectItem
{
public:
	explicit PlotPoint(QGraphicsScene *parent = 0);

	void setRight (QGraphicsLineItem *r) {m_right = r;}
	void setLeft (QGraphicsLineItem *l) {m_left = l;}

signals:

public slots:

protected:
	virtual void mousePressEvent (QGraphicsSceneMouseEvent *event);
	virtual void mouseReleaseEvent (QGraphicsSceneMouseEvent *event);
	virtual void mouseMoveEvent (QGraphicsSceneMouseEvent *event);
	virtual void hoverEnterEvent (QGraphicsSceneHoverEvent *event);
	virtual void hoverLeaveEvent (QGraphicsSceneHoverEvent *event);

private:

	bool m_moving;
	int m_yOffset, m_xOffset;

	QGraphicsLineItem *m_right;
	QGraphicsLineItem *m_left;
	QGraphicsTextItem *m_text;

};

#endif // PLOTPOINT_H
