#ifndef PLOTPOINT_H
#define PLOTPOINT_H

#include <QGraphicsRectItem>
#include <QGraphicsScene>

class PlotPoint : public QGraphicsRectItem
{
    Q_OBJECT
public:
	explicit PlotPoint(QGraphicsScene *parent = 0);

	void setRight (QGraphicsLineItem *r) {m_right = r;}
	void setLeft (QGraphicsLineItem *l) {m_left = l;}

signals:

public slots:

protected:
	virtual void mousePressEvent (QGraphicsSceneMouseEvent *);
	virtual void mouseReleaseEvent (QGraphicsSceneMouseEvent *);
	virtual void mouseMoveEvent (QGraphicsSceneMouseEvent *);
	virtual void hoverEnterEvent (QGraphicsSceneHoverEvent *);
	virtual void hoverLeaveEvent (QGraphicsSceneHoverEvent *);

private:

	bool m_moving;

	QGraphicsLineItem *m_right;
	QGraphicsLineItem *m_left;
	QGraphicsTextItem *m_text;

};

#endif // PLOTPOINT_H
