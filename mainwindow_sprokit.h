#ifndef MAINWINDOW_SPROKIT_H
#define MAINWINDOW_SPROKIT_H

#include <QMainWindow>
#include <QTimer>

#include "sprokitparameters.h"
#include "sprokitpresets.h"

class QLabel;

namespace Ui {
class MainWindow_Sprokit;
}

class MainWindow_Sprokit : public QMainWindow
{
	Q_OBJECT
	
public:
	explicit MainWindow_Sprokit(QWidget *parent = 0);
	~MainWindow_Sprokit();


private:
	QLabel *m_valueLabel;
	Ui::MainWindow_Sprokit *ui;
	QTimer valueHideTimer;
	bool m_running;
	QString m_inputFile;
	bool m_singleFile;
	SprokitParameters m_params;
	QVector<QByteArray> m_presets;
	SprokitPresetsWidget *m_presetDialog;

	void process(SprokitParameters &params);
	SprokitParameters getCurrentParameters();

	void writeSettings();
	void readSettings();

private Q_SLOTS:
	void openConfiguration();
	void openPresets();
	void hideValue();
	void cancelRun();
	void process();
	void aboutSprokit();

	void setGuiFromParams();
	void setPresetData(QByteArray data);
	void resetSettings();

	void setDensity(int val);
	void setResolution(int val);
	void setTimeSmearing(int val);

	// From GUI to set value tooltip
	void valueChanged(int value);
	void levelChange(int value);
	void percentageChange(int value);
};

#endif // MAINWINDOW_SPROKIT_H
