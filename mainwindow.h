#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>
#include <QListWidgetItem>

namespace Ui {
class MainWindow;
}

class RtSynth;
class FrequencyPlot;
class PresetsWidget;

class MainWindow : public QMainWindow {
	Q_OBJECT
public:
	MainWindow(QWidget *parent = 0);
	~MainWindow();

	QStringList currentAnalysisSettings();
	QStringList currentSynthesisSettings();

public slots:
	void process();
	void storeAnalysisPresetInItem(QListWidgetItem *item);
	void storeSynthesisPresetInItem(QListWidgetItem *item);
	void loadAnalysisPreset(QString fileName);
	void loadSynthPreset(QString fileName);
	void setAnalysisParameters(QStringList parameters);
	void setSynthesisParameters(QStringList parameters);

protected:
	void changeEvent(QEvent *e);

private:
	Ui::MainWindow *ui;
	RtSynth *m_rtsynth;
	FrequencyPlot *m_freqPlotFm;
	FrequencyPlot *m_freqPlotAm;
	PresetsWidget *m_AnalysisPresetsWidget;
	PresetsWidget *m_SynthPresetsWidget;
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
					 bool adaptiveThreshold, bool useThreshold,
					 double thAdjust,
					 double minPeak, double resolution2, double hop2,
					 double sidelobes2, bool useTransients,
					 double transThold, double driftFactor, double maxAmpChange, double randOffset, bool useVectorDistance, double trackBias);

private slots:
	void browseInput();
	void browseOutput();
	void playInput();
	void playOutput();
	void runRt(bool run);
};

#endif // MAINWINDOW_H
