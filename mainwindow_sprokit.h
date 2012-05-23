#ifndef MAINWINDOW_SPROKIT_H
#define MAINWINDOW_SPROKIT_H

#include <QMainWindow>
#include <QTimer>

class QLabel;

namespace Ui {
class MainWindow;
}

class SprokitParameters {
public:
	QString inputName;
	QString outputName;
	int numChnls;
	double modAmount;
	double amAmount;
	double mix;
	double predelay;
	double gain;
	double resolution;
	double hop;
	double sidelobes;
	bool synthbw;
	double bw;
	double att;
	double rel;
	double fmMaxJump;
	double fmRandomFreq;
	double amMaxJump;
	double amRandomFreq;
	bool separateOutFiles;
	bool useCurves;
	QList<QPointF> fmPoints;
	QList<QPointF> amPoints;
	bool adaptiveThreshold;
	bool useThreshold;
	double thAdjust;
	double minPeak;
	double driftFactor;
	double maxAmpChange;
	double randOffset;
	double decorrelation;
	bool useVectorDistance;
	double trackMemory;
};

class MainWindow : public QMainWindow
{
	Q_OBJECT
	
public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow();


private:
	QLabel *m_valueLabel;
	Ui::MainWindow *ui;
	QTimer valueHideTimer;
	bool m_running;

	void processFile(SprokitParameters &params);
	SprokitParameters getCurrentParameters();

private Q_SLOTS:
	void openConfiguration();

	// From GUI to set value tooltip
	void valueChanged(int value);
	void levelChange(int value);
	void mixChange(int value);


	void hideValue();
	void cancelRun();
	void processFile();
	void aboutSprokit();
	void setPreset(SprokitParameters newParams);
};

#endif // MAINWINDOW_SPROKIT_H
