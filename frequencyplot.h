#ifndef FREQUENCYPLOT_H
#define FREQUENCYPLOT_H

#include <QGraphicsView>
#include <QResizeEvent>

class FrequencyPlot : public QGraphicsView
{
    Q_OBJECT
public:
	explicit FrequencyPlot(QWidget *parent = 0);

signals:


public slots:

protected:
	virtual void resizeEvent(QResizeEvent * event);

private:
	QGraphicsScene *m_sc;
	QList<QGraphicsLineItem *> m_lines;
};

#endif // FREQUENCYPLOT_H
