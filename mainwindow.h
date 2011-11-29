#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

namespace Ui {
class MainWindow;
}

class RtSynth;
class FrequencyPlot;

class MainWindow : public QMainWindow {
	Q_OBJECT
public:
	MainWindow(QWidget *parent = 0);
	~MainWindow();

public slots:
	void process();

protected:
	void changeEvent(QEvent *e);

private:
	Ui::MainWindow *ui;
	RtSynth *m_rtsynth;
	FrequencyPlot *m_freqPlotFm;
	FrequencyPlot *m_freqPlotAm;
	bool m_running;

	void readSettings();
	void writeSettings();
	void processFile(QString inputName, QString outputName,
					 int numChnls, double modAmount,
					 double amAmount,
					 double mix, double gain,double sidelobes,
					 double resolution, double hop,
					 bool synthbw, double bw,
					 double att, double rel,
					 double maxJump, double randomFreq,
					 bool multipleFiles,
					 bool useCurves,
					 QList<QPointF> fmPoints,
					 QList<QPointF> amPoints,
					 double threshold, bool useThreshold,
					 double minPeak);

private slots:
	void browseInput();
	void browseOutput();
	void playInput();
	void playOutput();
	void runRt(bool run);
};

#endif // MAINWINDOW_H
