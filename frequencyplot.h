#ifndef FREQUENCYPLOT_H
#define FREQUENCYPLOT_H

#include <QGraphicsView>
#include <QResizeEvent>
#include <QPoint>
#include "plotpoint.h"

class FrequencyPlot : public QGraphicsView
{
    Q_OBJECT
public:
	explicit FrequencyPlot(QWidget *parent = 0);

	QList<QPointF> getPoints();
	void setPoints(QList<QPointF> points);
	void clearPoints();

	void setXMin(double val);
	void setXMax(double val) {m_xMax = val;}
	void setYMin(double val) {m_yMin = val;}
	void setYMax(double val) {m_yMax = val;}
	double getXMin() {return m_xMin;}
	double getXMax() {return m_xMax;}
	double getYMin() {return m_yMin;}
	double getYMax() {return m_yMax;}

signals:


public slots:

protected:
	virtual void resizeEvent(QResizeEvent * event);

private:
	double m_xMin, m_xMax;
	double m_yMin, m_yMax;
	QGraphicsScene *m_sc;
	PlotPoint *m_firstPoint;
	QList<QGraphicsLineItem *> m_lines;
};

#endif // FREQUENCYPLOT_H
