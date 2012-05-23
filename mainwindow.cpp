
#include <QSettings>
#include <QDebug>
#include <QFileDialog>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>

#include <iostream>
#include <cmath>

#include "mainwindow.h"
#include "presetswidget.h"
#include "sdifsynth.h"
#include "filesynth.h"
#include "ui_mainwindow.h"
#include "frequencyplot.h"
#include "modulatormatrix.h"

#ifdef SP_USE_JACK
#include "rtsynth.h"
#endif

#define SP_VERSION "0.5.0"

MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
	QStringList args = qApp->arguments();
	m_running = false;
	ui->setupUi(this);

	m_modulatorMatrix = new ModulatorMatrix(); // has to be here because it is used in a slot
	connect(ui->processButton, SIGNAL(released()),
			this, SLOT(process()));
	connect(ui->browseInputButton, SIGNAL(released()),
			this, SLOT(browseInput()));
	connect(ui->browseOutputButton, SIGNAL(released()),
			this, SLOT(browseOutput()));
	connect(ui->playInputPushButton, SIGNAL(clicked()),
			this, SLOT(playInput()));
	connect(ui->playOutputPushButton, SIGNAL(clicked()),
			this, SLOT(playOutput()));
	connect(ui->runRtButton, SIGNAL(toggled(bool)),
			this, SLOT(runRt(bool)));
	connect(ui->outputChannelsComboBox, SIGNAL(currentIndexChanged(QString)),
			this, SLOT(numChannelsChanged(QString)));
	ui->hopComboBox->addItem("Auto", -1.0);
	ui->hopComboBox->addItem("1ms", 1.0);
	ui->hopComboBox->addItem("2ms", 2.0);
	ui->hopComboBox->addItem("3ms", 3.0);
	ui->hopComboBox->addItem("4ms", 4.0);
	ui->hopComboBox->addItem("5ms", 5.0);
	ui->hopComboBox->addItem("6ms", 6.0);
	ui->hopComboBox->addItem("8ms", 8.0);
	ui->hopComboBox->addItem("10ms", 10.0);
	ui->hopComboBox->addItem("12ms", 12.0);
	ui->hopComboBox->addItem("15ms", 15.0);
	ui->hopComboBox->addItem("20ms", 20.0);

#ifdef SP_USEJACK
	m_rtsynth = 0;
#else
	ui->runRtButton->hide();
#endif

	m_freqPlotFm = new FrequencyPlot(this);
	ui->plotLayout->addWidget(m_freqPlotFm);
	m_freqPlotFm->show();
	QLabel *t = new QLabel("Frequency modulation");
	ui->plotLayout->addWidget(t, 0, Qt::AlignHCenter);
	m_freqPlotAm = new FrequencyPlot(this);
	m_freqPlotAm->hide();
	ui->plotLayout->addWidget(m_freqPlotAm);
	m_freqPlotAm->show();
	t = new QLabel("Amplitude modulation");
	ui->plotLayout->addWidget(t, 0, Qt::AlignHCenter);

	m_AnalysisPresetsWidget = new PresetsWidget(this, "Analysis Presets");
	m_AnalysisPresetsWidget->hide();
	m_AnalysisPresetsWidget->setWindowFlags(m_AnalysisPresetsWidget->windowFlags() | Qt::Window | Qt::WindowStaysOnTopHint);
	connect(ui->presetsButton, SIGNAL(clicked()), m_AnalysisPresetsWidget, SLOT(show()));
	connect(m_AnalysisPresetsWidget, SIGNAL(setPresetContents(QStringList)),
			this, SLOT(setAnalysisParameters(QStringList)));
	connect(m_AnalysisPresetsWidget, SIGNAL(requestStorePreset(QListWidgetItem*)),
			this, SLOT(storeAnalysisPresetInItem(QListWidgetItem*)));
	connect(m_AnalysisPresetsWidget, SIGNAL(requestLoadPreset(QString)),
			this, SLOT(loadAnalysisPreset(QString)));

	m_SynthPresetsWidget = new PresetsWidget(this, "Synthesizer Presets");
	m_SynthPresetsWidget->hide();
	m_SynthPresetsWidget->setWindowFlags(m_SynthPresetsWidget->windowFlags() | Qt::Window | Qt::WindowStaysOnTopHint);
	connect(ui->presetsButton, SIGNAL(clicked()), m_SynthPresetsWidget, SLOT(show()));
	connect(m_SynthPresetsWidget, SIGNAL(setPresetContents(QStringList)),
			this, SLOT(setSynthesisParameters(QStringList)));
	connect(m_SynthPresetsWidget, SIGNAL(requestStorePreset(QListWidgetItem*)),
			this, SLOT(storeSynthesisPresetInItem(QListWidgetItem*)));
	connect(m_SynthPresetsWidget, SIGNAL(requestLoadPreset(QString)),
			this, SLOT(loadSynthPreset(QString)));

	if (args.size() == 5) {
		QString file = args.at(1);
		QString outfile = args.at(2);
		loadAnalysisPreset(args.at(3));
		loadSynthPreset(args.at(4));

		ui->inputLineEdit->setText(file);
		ui->outputLineEdit->setText(outfile);
		process();
		exit(0);
		qApp->quit();
		qDebug() << "After quit. You shouldn't see me.";
	}
	else {
		qWarning() << "Command line argument error. Unrecognized arguments.";
	}
	readSettings();
	setWindowTitle("SpatialProcessor ver. " + QString(SP_VERSION));
	m_topology = Topology(ui->outputChannelsComboBox->currentText().toInt() );
	m_modulatorMatrix->setSpeakerTopology(m_topology);
//	m_modulatorMatrix->show();
}

MainWindow::~MainWindow()
{
	writeSettings();
	delete m_AnalysisPresetsWidget;
	delete m_SynthPresetsWidget;
	delete m_modulatorMatrix;
	delete ui;
}

QStringList MainWindow::currentAnalysisSettings()
{
	QStringList s;
	s << QString::number(ui->resolutionSpinBox->value());
	s << QString::number(ui->hopComboBox->itemData(ui->hopComboBox->currentIndex(),
										   Qt::UserRole).toDouble());
	s << QString::number(ui->sidelobesSpinBox->value());
	s << QString::number(ui->attSpinBox->value());
	s << QString::number(ui->relSpinBox->value());
	s << QString::number(ui->thresholdSpinBox->value());
	s << (ui->thresholdCheckBox->isChecked() ? QString("TH") : QString("NOTH"));
	s << (ui->adaptiveCheckBox->isChecked() ? QString("AD") : QString("NOAD"));
	s << QString::number(ui->minPeakSpinBox->value());
	s << (ui->minPeakCheckBox->isChecked() ? QString("MP") : QString("NOMP"));
	s << QString::number(ui->driftFactorSpinBox->value());
	s << QString::number(ui->maxAmpChangeSpinBox->value());
	s << (ui->vectorDistanceCheckBox->isChecked() ? QString("VD") : QString("NOVD"));
	s << QString::number(ui->trackMemoryDoubleSpinBox->value());
	return s;

}

QStringList MainWindow::currentSynthesisSettings()
{
	QStringList s;
	s << QString::number(ui->modAmountSpinBox->value());
	s << QString::number(ui->amAmountSpinBox->value());
	s << QString::number(ui->mixSpinBox->value());
	s << QString::number(ui->gainSpinBox->value());
	s << (ui->bwCheckBox->isChecked() ? QString("BW") : QString("NOBW"));
	s << QString::number(ui->bwSpinBox->value());
	s << QString::number(ui->fmMaxJumpSpinBox->value());
	s << QString::number(ui->fmRandomFreqSpinBox->value());
	s << QString::number(ui->amMaxJumpSpinBox->value());
	s << QString::number(ui->amRandomFreqSpinBox->value());
	s << (ui->useCurvesCheckBox->isChecked() ? "CV" : "NOCV");
	s << QString::number(ui->outputChannelsComboBox->currentText().toInt());
	s << (ui->multipleFilesCheckBox->isChecked()? "MF" : "NOMF");
	s << QString::number(ui->randOffsetSpinBox->value());
	s << QString::number(ui->decorrelationSpinBox->value());
	s << QString::number(ui->predelaySpinBox->value());
	QList<QPointF> fmPoints = m_freqPlotFm->getPoints();
	QString pointsString = QString::number(fmPoints.size()) + ":";
	foreach (QPointF point, fmPoints) {
		pointsString += QString::number(point.x()) + "," +  QString::number(point.y());
		pointsString += "_";
	}
	pointsString.chop(1);
	s << pointsString;

	QList<QPointF> amPoints = m_freqPlotAm->getPoints();
	pointsString = QString::number(amPoints.size()) + ":";
	foreach (QPointF point, amPoints) {
		pointsString += QString::number(point.x()) + "," +  QString::number(point.y());
		pointsString += "_";
	}
	pointsString.chop(1);
	s << pointsString;
	return s;
}

void MainWindow::process()
{
	if (m_running == true) {
		m_running = false;
		ui->processButton->setChecked(false);
		ui->processButton->setText(tr("Process"));
		return;
	}

	std::vector<std::vector<double> > mat = m_modulatorMatrix->getModulationMatrix();
	int numChnls = ui->outputChannelsComboBox->currentText().toInt();
	QString inputName = ui->inputLineEdit->text();
	QString outputName = ui->outputLineEdit->text();
	double modAmount = ui->modAmountSpinBox->value()/100.0;
	double amAmount = ui->amAmountSpinBox->value()/100.0;
	double mix = ui->mixSpinBox->value()/100.0;
	double predelay = ui->predelaySpinBox->value();
	double gain = pow(10,ui->gainSpinBox->value()/10.0);
	double resolution = ui->resolutionSpinBox->value();
	double hop = ui->hopComboBox->itemData(ui->hopComboBox->currentIndex(),
										   Qt::UserRole).toDouble();
	double thresholdAdjust = ui->thresholdSpinBox->value();
	bool useThreshold = ui->thresholdCheckBox->isChecked();
	bool adaptiveThreshold = ui->adaptiveCheckBox->isChecked();
	double minPeak = ui->minPeakSpinBox->value();
	if (!ui->minPeakCheckBox->isChecked()) {
		minPeak = -9999.0;
	}
	double driftFactor = ui->driftFactorSpinBox->value()/100;
	double maxAmpChange = ui->maxAmpChangeSpinBox->value();
	bool useVectorDistance = ui->vectorDistanceCheckBox->isChecked();
	double trackMemory = ui->trackMemoryDoubleSpinBox->value();
	double sidelobes = ui->sidelobesSpinBox->value();
	bool synthbw = ui->bwCheckBox->isChecked();
	double bw;
	if (synthbw) {
		bw = ui->bwSpinBox->value();
	} else {
		bw = 0;
	}
	double att = ui->attSpinBox->value();
	double rel = ui->relSpinBox->value();
	double fmMaxJump = ui->fmMaxJumpSpinBox->value();
	double fmRandomFreq = ui->fmRandomFreqSpinBox->value();
	double amMaxJump = ui->amMaxJumpSpinBox->value();
	double amRandomFreq = ui->amRandomFreqSpinBox->value();
	double randOffset = ui->randOffsetSpinBox->value();
	double decorrelation = ui->decorrelationSpinBox->value();
	bool separateOutFiles = ui->multipleFilesCheckBox->isChecked();
	bool useCurves = ui->useCurvesCheckBox->isChecked();
	QList<QPointF> fmPoints = m_freqPlotFm->getPoints();
	QList<QPointF> amPoints = m_freqPlotAm->getPoints();
	ui->processButton->setText(tr("Stop"));
	m_running = true;
	processFile(inputName, outputName,
				numChnls, modAmount,
				amAmount, mix, predelay, gain,
				resolution, hop, sidelobes,
				synthbw, bw,
				att, rel,
				fmMaxJump, fmRandomFreq,
				amMaxJump, amRandomFreq,
				separateOutFiles, useCurves, fmPoints, amPoints,
				adaptiveThreshold, useThreshold, thresholdAdjust, minPeak,
				driftFactor, maxAmpChange, randOffset,
				decorrelation,
				useVectorDistance, trackMemory);
	ui->processButton->setChecked(false);
	ui->processButton->setText(tr("Process"));
}

void MainWindow::storeAnalysisPresetInItem(QListWidgetItem *item)
{
	item->setData(Qt::UserRole, QVariant(currentAnalysisSettings()));
	QMessageBox::information(this, tr("Saved"), tr("Saved Anaysis preset"));
}

void MainWindow::storeSynthesisPresetInItem(QListWidgetItem *item)
{
	item->setData(Qt::UserRole, QVariant(currentSynthesisSettings()));
	QMessageBox::information(this, tr("Saved"), tr("Saved Synth preset"));
}

void MainWindow::loadAnalysisPreset(QString fileName)
{
	QFile f(fileName);
	if (f.open(QIODevice::ReadOnly)) {
		QString fileData(f.readAll());
		f.close();
		QStringList lines = fileData.split("\n");
		if (lines.isEmpty() || lines.takeFirst() != "PRESET:Analysis Presets") {
			QMessageBox::critical(this, tr("Error"), tr("Wrong analysis preset format."));
			return;
		}
		if (lines.size() == 3) {
			// Discard preset name (at position 0)
			setAnalysisParameters(lines.at(1).split("||"));
		} else {
			QMessageBox::critical(this, tr("Error"), tr("Format not recognized."));
		}
	} else {
		QMessageBox::critical(this, tr("Error"), tr("Could not load file.\n%1").arg(fileName));
	}
}

void MainWindow::loadSynthPreset(QString fileName)
{
	QFile f(fileName);
	if (f.open(QIODevice::ReadOnly)) {
		QString fileData(f.readAll());
		f.close();
		QStringList lines = fileData.split("\n");
		if (lines.isEmpty() || lines.takeFirst() != "PRESET:Synthesizer Presets") {
			QMessageBox::critical(this, tr("Error"), tr("Wrong synth preset format."));
			return;
		}
		if (lines.size() == 3) {
			// Discard preset name (at position 0)
			setSynthesisParameters(lines.at(1).split("||"));
		} else {
			QMessageBox::critical(this, tr("Error"), tr("Format not recognized."));
		}
	} else {
		QMessageBox::critical(this, tr("Error"), tr("Could not load file.\n%1").arg(fileName));
	}
}

void MainWindow::setAnalysisParameters(QStringList parameters)
{
	if (parameters.size() < 14) {
		QMessageBox::critical(this, tr("Error"), tr("Error setting preset values"));
		return;
	}
	ui->resolutionSpinBox->setValue(parameters.at(0).toInt());
	ui->hopComboBox->setCurrentIndex(ui->hopComboBox->findData(parameters.at(1).toDouble()));
	ui->sidelobesSpinBox->setValue(parameters.at(2).toDouble());
	ui->attSpinBox->setValue(parameters.at(3).toDouble());
	ui->relSpinBox->setValue(parameters.at(4).toDouble());
	ui->thresholdSpinBox->setValue(parameters.at(5).toDouble());
	ui->thresholdCheckBox->setChecked(parameters.at(6) == "TH");
	ui->adaptiveCheckBox->setChecked(parameters.at(7) == "AD");
	ui->minPeakSpinBox->setValue(parameters.at(8).toDouble());
	ui->minPeakCheckBox->setChecked(parameters.at(9) == "MP");
	ui->driftFactorSpinBox->setValue(parameters.at(10).toDouble());
	ui->maxAmpChangeSpinBox->setValue(parameters.at(11).toDouble());
	ui->vectorDistanceCheckBox->setChecked(parameters.at(12) == "VD");
	ui->trackMemoryDoubleSpinBox->setValue(parameters.at(13).toDouble());
}

void MainWindow::setSynthesisParameters(QStringList parameters)
{
	if (parameters.size() < 15) {
		QMessageBox::critical(this, tr("Error"), tr("Error setting preset values"));
		return;
	}
	ui->modAmountSpinBox->setValue(parameters.at(0).toDouble());
	ui->amAmountSpinBox->setValue(parameters.at(1).toDouble());
	ui->mixSpinBox->setValue(parameters.at(2).toDouble());
	ui->gainSpinBox->setValue(parameters.at(3).toDouble());
	ui->bwCheckBox->setChecked(parameters.at(4) == "BW");
	ui->bwSpinBox->setValue(parameters.at(5).toDouble());
	ui->fmMaxJumpSpinBox->setValue(parameters.at(6).toDouble());
	ui->fmRandomFreqSpinBox->setValue(parameters.at(7).toDouble());
	ui->amMaxJumpSpinBox->setValue(parameters.at(8).toDouble());
	ui->amRandomFreqSpinBox->setValue(parameters.at(9).toDouble());
	ui->useCurvesCheckBox->setChecked(parameters.at(10) == "CV");
	ui->outputChannelsComboBox->setCurrentIndex(ui->outputChannelsComboBox->findText(parameters.at(11)));
	ui->multipleFilesCheckBox->setChecked(parameters.at(12) == "MF");
	ui->randOffsetSpinBox->setValue(parameters.at(13).toDouble());
	ui->decorrelationSpinBox->setValue(parameters.at(14).toDouble());
	ui->predelaySpinBox->setValue(parameters.at(15).toDouble());

	QList<QPointF> fmPoints;
	QStringList pointsData = parameters.at(16).split(":");
	int numPoints = pointsData.takeFirst().toInt();
	QStringList pointsString = pointsData.takeFirst().split("_");
	if (pointsString.size() != numPoints) {
		qDebug() << "Error loading am points preset data";
		return;
	}
	foreach (QString point, pointsString) {
		QStringList values = point.split(",");
		if (values.size() != 2) {
			qDebug() << "Formatting error in preset.";
			return;
		}
		QPointF p(values.at(0).toDouble(), values.at(1).toDouble());
		fmPoints << p;
	}
	m_freqPlotFm->setPoints(fmPoints);

	QList<QPointF> amPoints;
	pointsData = parameters.at(17).split(":");
	numPoints = pointsData.takeFirst().toInt();
	pointsString = pointsData.takeFirst().split("_");
	if (pointsString.size() != numPoints) {
		qDebug() << "Error loading am points preset data";
		return;
	}
	foreach (QString point, pointsString) {
		QStringList values = point.split(",");
		if (values.size() != 2) {
			qDebug() << "Formatting error in preset.";
			return;
		}
		QPointF p(values.at(0).toDouble(), values.at(1).toDouble());
		amPoints << p;
	}
	m_freqPlotAm->setPoints(amPoints);
}

void MainWindow::changeEvent(QEvent *e)
{
	QMainWindow::changeEvent(e);
	switch (e->type()) {
	case QEvent::LanguageChange:
		ui->retranslateUi(this);
		break;
	default:
		break;
	}
}

void MainWindow::readSettings()
{
	QSettings s("Cabrera", "SpatialProcessor");
	ui->inputLineEdit->setText(s.value("input").toString());
	ui->outputLineEdit->setText(s.value("output").toString());
	ui->outputChannelsComboBox->setCurrentIndex(
				ui->outputChannelsComboBox->findText(QString::number(s.value("outputChannels", 4).toInt())));
	ui->modAmountSpinBox->setValue(s.value("fmAmount", 5.0).toDouble());
	ui->amAmountSpinBox->setValue(s.value("amAmount", 0.0).toDouble());
	ui->mixSpinBox->setValue(s.value("mix", 100.0).toDouble());
	ui->predelaySpinBox->setValue(s.value("predelay", 0.0).toDouble());
	ui->gainSpinBox->setValue(s.value("gain", 0.0).toDouble());
	ui->resolutionSpinBox->setValue(s.value("resolution", 120.0).toDouble());
	ui->hopComboBox->setCurrentIndex(s.value("hop", 0).toInt());
	ui->sidelobesSpinBox->setValue(s.value("sidelobes", -75.0).toDouble());
	ui->thresholdCheckBox->setChecked(s.value("useThreshold", true).toBool());
	ui->adaptiveCheckBox->setChecked(s.value("adaptiveTh", true).toBool());
	ui->thresholdSpinBox->setValue(s.value("threshold", -80.0).toDouble());
	ui->minPeakCheckBox->setChecked(s.value("useMinPeak", true).toBool());
	ui->minPeakSpinBox->setValue(s.value("minPeak", -90.0).toDouble());
	ui->bwCheckBox->setChecked(s.value("synthbw", true).toBool());
	ui->driftFactorSpinBox->setValue(s.value("driftFactor", 10).toDouble());
	ui->maxAmpChangeSpinBox->setValue(s.value("maxAmpChange", 40).toDouble());
	ui->vectorDistanceCheckBox->setChecked(s.value("vectorDistance", true).toBool());
	ui->trackMemoryDoubleSpinBox->setValue(s.value("trackMemory", 0.0).toDouble());
	ui->bwSpinBox->setValue(s.value("bw", 1.0).toDouble());
	ui->attSpinBox->setValue(s.value("att", 0.01).toDouble());
	ui->relSpinBox->setValue(s.value("rel", 0.01).toDouble());
	ui->fmMaxJumpSpinBox->setValue(s.value("fmMaxJump", 1).toDouble());
	ui->fmRandomFreqSpinBox->setValue(s.value("fmRandomFreq", 12.0).toDouble());
	ui->amMaxJumpSpinBox->setValue(s.value("amMaxJump", 0.5).toDouble());
	ui->amRandomFreqSpinBox->setValue(s.value("amRandomFreq", 20.0).toDouble());
	ui->randOffsetSpinBox->setValue(s.value("randOffset", 1.0).toDouble());
	ui->decorrelationSpinBox->setValue(s.value("decorrelation", 100.0).toDouble());
	ui->multipleFilesCheckBox->setChecked(s.value("multipleFiles").toBool());
	ui->useCurvesCheckBox->setChecked(s.value("useCurves").toBool());
	QList<QVariant> points = s.value("fmPoints").toList();
	QList<QPointF> finalPoints;
	for (int i = 0; i < points.size(); i++) {
		finalPoints << points[i].toPointF();
	}
	m_freqPlotFm->setPoints(finalPoints);
	points = s.value("amPoints").toList();
	finalPoints.clear();
	for (int i = 0; i < points.size(); i++) {
		finalPoints << points[i].toPointF();
	}
	m_freqPlotAm->setPoints(finalPoints);
	QStringList presets = s.value("analysisPresets").toStringList();
	while (presets.size() > 1) {
		QString name = presets.takeFirst();
		QString contents = presets.takeFirst();
		m_AnalysisPresetsWidget->createPreset(name,contents);
	}

	presets = s.value("synthesisPresets").toStringList();
	while (presets.size() > 1) {
		QString name = presets.takeFirst();
		QString contents = presets.takeFirst();
		m_SynthPresetsWidget->createPreset(name,contents);
	}
}

void MainWindow::writeSettings()
{
	qDebug() << "MainWindow::writeSettings";
	QSettings s("Cabrera", "SpatialProcessor");
	s.setValue("input", ui->inputLineEdit->text());
	s.setValue("output", ui->outputLineEdit->text());
	s.setValue("outputChannels", ui->outputChannelsComboBox->currentText().toInt());
	s.setValue("fmAmount", ui->modAmountSpinBox->value());
	s.setValue("amAmount", ui->amAmountSpinBox->value());
	s.setValue("mix", ui->mixSpinBox->value());
	s.setValue("predelay", ui->predelaySpinBox->value());
	s.setValue("gain", ui->gainSpinBox->value());
	s.setValue("resolution", ui->resolutionSpinBox->value());
	s.setValue("hop", ui->hopComboBox->currentIndex());
	s.setValue("sidelobes", ui->sidelobesSpinBox->value());
	s.setValue("useThreshold", ui->thresholdCheckBox->isChecked());
	s.setValue("adaptiveTh", ui->adaptiveCheckBox->isChecked());
	s.setValue("threshold", ui->thresholdSpinBox->value());
	s.setValue("useMinPeak", ui->minPeakCheckBox->isChecked());
	s.setValue("minPeak", ui->minPeakSpinBox->value());
	s.setValue("driftFactor", ui->driftFactorSpinBox->value());
	s.setValue("maxAmpChange", ui->maxAmpChangeSpinBox->value());
	s.setValue("vectorDistance", ui->vectorDistanceCheckBox->isChecked());
	s.setValue("trackMemory", ui->trackMemoryDoubleSpinBox->value());
	s.setValue("bw", ui->bwSpinBox->value());
	s.setValue("att", ui->attSpinBox->value());
	s.setValue("rel", ui->relSpinBox->value());
	s.setValue("synthbw", ui->bwCheckBox->isChecked());
	s.setValue("fmMaxJump", ui->fmMaxJumpSpinBox->value());
	s.setValue("fmRandomFreq", ui->fmRandomFreqSpinBox->value());
	s.setValue("amMaxJump", ui->amMaxJumpSpinBox->value());
	s.setValue("amRandomFreq", ui->amRandomFreqSpinBox->value());
	s.setValue("decorrelation", ui->decorrelationSpinBox->value());
	s.setValue("multipleFiles", ui->multipleFilesCheckBox->isChecked());
	s.setValue("useCurves", ui->useCurvesCheckBox->isChecked());
	QList<QPointF> points = m_freqPlotFm->getPoints();
	QVariantList finalPoints;
	for (int i = 0; i < points.size(); i++) {
		finalPoints << QVariant(points[i]);
	}
	s.setValue("fmPoints", finalPoints);
	points = m_freqPlotAm->getPoints();
	finalPoints.clear();
	for (int i = 0; i < points.size(); i++) {
		finalPoints << QVariant(points[i]);
	}
	s.setValue("amPoints", finalPoints);
	QStringList presets = m_AnalysisPresetsWidget->getPresets();
	s.setValue("analysisPresets", presets);
	presets = m_SynthPresetsWidget->getPresets();
	s.setValue("synthesisPresets", presets);
}

void MainWindow::processFile(QString inputName, QString outputName,
							 int numChnls, double modAmount,
							 double amAmount,
							 double mix, double predelay, double gain,
							 double resolution, double hop, double sidelobes,
							 bool synthbw, double bw,
							 double att, double rel,
							 double fmMaxJump, double fmRandomFreq,
							 double amMaxJump, double amRandomFreq,
							 bool separateOutFiles,
							 bool useCurves,
							 QList<QPointF> fmPoints,
							 QList<QPointF> amPoints,
							 bool adaptiveThreshold, bool useThreshold, double thAdjust,
							 double minPeak,
							 double driftFactor, double maxAmpChange, double randOffset,
							 double decorrelation,
							 bool useVectorDistance, double trackMemory)
{
	qDebug() << "MainWindow::processFile() " <<  inputName << " "
			 <<  outputName << " " << numChnls << modAmount;
	int numOscillators = 1024;
	int bufferSize = 512;
	double sampleRate = 44100;
	if (!QFile::exists(inputName)) {
		QMessageBox::critical(this, "Error",
							  tr("Could not find file:\%1").arg(inputName));
		return;
	}
	if (inputName.endsWith(".sdif", Qt::CaseInsensitive)) {
		qDebug() << "SDIF not supported.";
//		SdifSynth synth(sampleRate, 1, numChnls, inputName.toStdString(),
//						outputName.toStdString(), numOscillators,
//						1, bufferSize);
//		synth.setPmModulationDepth(modAmount);
//		synth.setAmModulationDepth(amAmount);
//		synth.setMix(mix);
//		synth.setGain(gain);
//		//	synth.setResolution(resolution);
//		//	synth.setHop(hop);
//		synth.setMinJump(minJump);
//		synth.setMaxJump(maxJump);
//		synth.setRandomFrequency(randomFreq);
//		//  TestFileSynth synth(ui->outputLineEdit->text().toStdString());
//		synth.syntheziseFile();
	}
	else { // Try to open as soundfile
		int numFileChannels = FileSynth::getNumChannels(inputName.toStdString());
		clock_t startTime = clock();
		ui->progressBar->setValue(0);
		for(int channelIndex = 0; channelIndex < numFileChannels; channelIndex++) {
			std::string outFileName;
			if (numFileChannels == 1) {
				outFileName = outputName.toStdString();
			} else {
				outFileName = outputName.insert(outputName.lastIndexOf("."), "-" + QString::number(channelIndex)).toStdString();
			}
			FileSynth synth(sampleRate, channelIndex, numChnls,
			                inputName.toStdString(),
			                outFileName,
							numOscillators, 0, bufferSize, separateOutFiles);
			synth.setParameter(Synth::SP_PARAM_RESOLUTION, resolution);
			synth.setParameter(Synth::SP_PARAM_HOP, hop);
			synth.setParameter(Synth::SP_PARAM_SIDELOBES, sidelobes);
			if (synthbw) {
				synth.setParameter(Synth::SP_PARAM_BW, bw);
			}
			else {
				synth.setParameter(Synth::SP_PARAM_BW, 0);
			}
			synth.setParameter(Synth::SP_PARAM_ATT_TIME, att);
			synth.setParameter(Synth::SP_PARAM_REL_TIME, rel);
			synth.setParameter(Synth::SP_PARAM_ADAPTIVE_THRESHOLD, adaptiveThreshold);
			synth.setParameter(Synth::SP_PARAM_USE_THRESHOLD, useThreshold);
			synth.setParameter(Synth::SP_PARAM_TH_ADJUST, thAdjust);
			synth.setParameter(Synth::SP_PARAM_MIN_PEAK, minPeak);
			synth.setParameter(Synth::SP_PARAM_DRIFT_FACTOR, driftFactor);
			synth.setParameter(Synth::SP_PARAM_MAX_AMP_CHANGE, maxAmpChange);
			synth.setParameter(Synth::SP_PARAM_VECTOR_DISTANCE, useVectorDistance);
			synth.setParameter(Synth::SP_PARAM_TRACK_BIAS, trackMemory);

			synth.setParameter(Synth::SP_PARAM_FMDEPTH, modAmount);
			synth.setParameter(Synth::SP_PARAM_AMDEPTH,amAmount);
			synth.setParameter(Synth::SP_PARAM_MIX, mix);
			synth.setParameter(Synth::SP_PARAM_PREDELAY, predelay);
			synth.setParameter(Synth::SP_PARAM_GAIN, gain);
			synth.setParameter(Synth::SP_PARAM_FMMAXJUMP, fmMaxJump);
			synth.setParameter(Synth::SP_PARAM_FMRANDOMFREQ, fmRandomFreq);
			synth.setParameter(Synth::SP_PARAM_AMMAXJUMP, amMaxJump);
			synth.setParameter(Synth::SP_PARAM_AMRANDOMFREQ, amRandomFreq);
			synth.setParameter(Synth::SP_PARAM_RANDOFFSET, randOffset);
			synth.setParameter(Synth::SP_PARAM_DECORR, decorrelation);
			QList<ModBreakpoint> fmPoints_;
			QList<ModBreakpoint> amPoints_;
			if (useCurves) {
				foreach (QPointF bp, fmPoints) {
					ModBreakpoint bp_;
					bp_.frequency = bp.x();
					bp_.modulation = bp.y();
					fmPoints_ << bp_;
				}
				foreach (QPointF bp, amPoints) {
					ModBreakpoint bp_;
					bp_.frequency = bp.x();
					bp_.modulation = bp.y();
					amPoints_ << bp_;
				}
			} else {
				ModBreakpoint bp;
				bp.modulation = 1.0;
				bp.frequency = 0.0;
				fmPoints_ << bp;
				amPoints_ << bp;
				bp.frequency = 22050.0;
				fmPoints_ << bp;
				amPoints_ << bp;
			}

			synth.setFmModBreakpoints(fmPoints_);
			synth.setAmModBreakpoints(amPoints_);

			//		std::vector<std::vector<double> > matrix = getModulationMatrix();

			//  TestFileSynth synth(ui->outputLineEdit->text().toStdString());
			std::cerr << "---START---" << std::endl;
			int ret = 0;
			while (ret == 0 && m_running) {
				if (separateOutFiles) {
					ret = synth.processBuffer();
				} else {
					ret = synth.processBufferInterleaved();
				}
				int done = 100*(channelIndex + (synth.percentageDone()/100.0))/(double) numFileChannels;
				ui->progressBar->setValue(done);
				qApp->processEvents();
				// winsize + 2*hopsize / buffer size (rounded upwards)
			}
		}
		m_running = false;
#ifdef SP_STORE_INTERNAL_DATA
//		InternalData d = synth.getAnalysisData();
//		std::cout << "Reassignment report ---" << std::endl;
//		for (int i = 0; i < d.samples.size(); i++) {
//			std::cout << d.samples[i] << " " << d.winsize[i] << " " << d.numRejected[i] << " " << d.maxAbsReassignment[i]
//					  << " " << (d.minAbsReassignment[i] == 9999 ? 0 : d.minAbsReassignment[i])
//					  << " " << d.avgReassignment[i] << " " << d.minReassignment[i]
//					  << " " << d.maxReassignment[i] << std::endl;
//		}

#endif
		std::cerr << "---END---" << std::endl;
		qDebug() << " " << outputName
				  << " process time:" << (clock() - startTime)/(double) CLOCKS_PER_SEC
				  << " secs.";
	}
	//  qDebug() << "MainWindow::process() finished.";
}

void MainWindow::browseInput()
{
	QString fileName = QFileDialog::getOpenFileName
			(this,
			 tr("Select Input File"), ui->inputLineEdit->text(),
			 tr("Known files (*.sdif *.SDIF *.wav *.aif *.aiff);;SDIF Files (*.sdif *.SDIF);;Wav files (*.wav);;Aif files (*.aif)"));
	if (!fileName.isEmpty()) {
		ui->inputLineEdit->setText(fileName);
	}
}

void MainWindow::browseOutput()
{
	QString fileName = QFileDialog::getSaveFileName
			(this,
			 tr("Select Output File"), ui->outputLineEdit->text());
	if (!fileName.isEmpty()) {
		ui->outputLineEdit->setText(fileName);
	}
}

void MainWindow::playInput()
{
	QDesktopServices::openUrl(QUrl("file://" + ui->inputLineEdit->text()));
}

void MainWindow::playOutput()
{
	QDesktopServices::openUrl(QUrl("file://" + ui->outputLineEdit->text()));
}

void MainWindow::numChannelsChanged(QString text)
{
	m_topology = Topology(text.toInt() );
	m_modulatorMatrix->setSpeakerTopology(m_topology);
}

void MainWindow::runRt(bool run)
{
	//  qDebug() << "MainWindow::runRt " << run;
#ifdef SP_USEJACK
	if (run) {
		if (m_rtsynth == 0) {
			ui->runRtButton->setText("Stop Realtime");
			m_rtsynth = new RtSynth(1, ui->outputChannelsComboBox->currentText().toInt());
		}
	}
	else {
		ui->runRtButton->setChecked(false);
		if (m_rtsynth != 0) {
			ui->runRtButton->setText("Run in Realtime");
			delete m_rtsynth;
			m_rtsynth = 0;
		}
	}
#else
	Q_UNUSED(run);
#endif
}

