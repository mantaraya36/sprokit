#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>
#include <QListWidgetItem>
#include "topology.h"

namespace Ui {
class MainWindow;
}

class RtSynth;
class FrequencyPlot;
class PresetsWidget;
class ModulatorMatrix;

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
	ModulatorMatrix *m_modulatorMatrix;
	Topology m_topology;
	bool m_running;

	void readSettings();
	void writeSettings();
	void processFile(QString inputName, QString outputName,
					 int numChnls, double modAmount,
					 double amAmount,
					 double mix, double predelay,double gain,
					 double resolution, double hop,
					 double sidelobes, bool synthbw,
					 double bw, double att,
					 double rel, double fmMaxJump,
					 double fmRandomFreq,
					 double amMaxJump,
					 double amRandomFreq,
					 bool multipleFiles,
					 bool useCurves, QList<QPointF> fmPoints,
					 QList<QPointF> amPoints,
					 bool adaptiveThreshold,
					 bool useThreshold, double thAdjust, double minPeak, double driftFactor,
					 double maxAmpChange, double randOffset, double decorrelation, bool useVectorDistance, double trackMemory);


private slots:
	void browseInput();
	void browseOutput();
	void playInput();
	void playOutput();
	void numChannelsChanged(QString text);
	void runRt(bool run);
};

#endif // MAINWINDOW_H
