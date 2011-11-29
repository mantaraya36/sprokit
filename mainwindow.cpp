
#include <QSettings>
#include <QDebug>
#include <QFileDialog>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>

#include <iostream>
#include <cmath>

#include "mainwindow.h"
#include "sdifsynth.h"
#include "filesynth.h"
#include "ui_mainwindow.h"
#include "frequencyplot.h"
#ifdef SP_USE_JACK
#include "rtsynth.h"
#endif

MainWindow::MainWindow(QWidget *parent) :
	QMainWindow(parent),
	ui(new Ui::MainWindow)
{
	QStringList args = qApp->arguments();
	m_running = false;
	if (args.size() == 2) { // Single argument, so treat as path
		QString samplePath = "../Signals/";  //Default path
		if (QDir(args.at(1)).exists()) {
			samplePath = args.at(1);
		}
		qDebug() << "Processing path: " << samplePath;
		QStringList nameFilters;
		nameFilters << "*.wav";
		//    QString path = QDir::currentPath() + QDir::separator() + samplePath;
		QStringList files = QDir(samplePath).entryList(nameFilters,QDir::Files);
		foreach(QString file, files) {
			int numChnls = 2;
			double modAmount = 0.0;
			double amAmount = 0.0;
			double mix = 1.0;
			double gain = 1.0;
			double resolution = 120;
			double hop = -1;
			double sidelobes = -75.0;
			bool synthbw = true;
			double bw = 1.0;
			double att = 0.01;
			double rel = 0.01;
			double maxJump = 0.5;
			double randomFreq = 85.0;
			double threshold = sidelobes;
			bool useThreshold = true;
			double minPeak = -120;
			bool multipleFiles = true;
			QPointF bp;
			QList<QPointF> fmPoints;
			QList<QPointF> amPoints;

			qDebug() << "Processing file:" << file << QString("numChnls=%1 modAmount=%2 mix=%3").arg(numChnls).arg(modAmount).arg(mix);
			processFile(samplePath + QDir::separator() + file, file,
						2, modAmount, amAmount, mix, gain, resolution, hop, sidelobes,
						synthbw, bw,
						att, rel,
						maxJump, randomFreq, multipleFiles, false, fmPoints, amPoints,
						threshold, useThreshold, minPeak);
		}
	}
	else {
		qWarning() << "Command line argument error. Unrecognized arguments.";
	}
	ui->setupUi(this);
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

	readSettings();
}

MainWindow::~MainWindow()
{
	writeSettings();
	delete ui;
}

void MainWindow::process()
{
	if (!ui->processButton->isChecked() || m_running == true) {
		m_running = false;
		ui->processButton->setText(tr("Process"));
		return;
	}
	ui->processButton->setText(tr("Stop"));
	int numChnls = ui->outputChannelsSpinBox->value();
	QString inputName = ui->inputLineEdit->text();
	QString outputName = ui->outputLineEdit->text();
	double modAmount = ui->modAmountSpinBox->value()/100.0;
	double amAmount = ui->amAmountSpinBox->value()/100.0;
	double mix = ui->mixSpinBox->value()/100.0;
	double gain = pow(10,ui->gainSpinBox->value()/10.0);
	double resolution = ui->resolutionSpinBox->value();
	double hop = ui->hopComboBox->itemData(ui->hopComboBox->currentIndex(),
										   Qt::UserRole).toDouble();
	double threshold = ui->thresholdSpinBox->value();
	bool useThreshold = ui->thresholdCheckBox->isChecked();
	double minPeak = ui->minPeakSpinBox->value();
	if (!ui->minPeakCheckBox->isChecked()) {
		minPeak = -9999.0;
	}
	double sidelobes = ui->sidelobesSpinBox->value();
	bool synthbw = ui->bwCheckBox->isChecked();
	double bw = ui->bwSpinBox->value();
	double att = ui->attSpinBox->value();
	double rel = ui->relSpinBox->value();
	double maxJump = ui->maxJumpSpinBox->value();
	double randomFreq = ui->randomFreqSpinBox->value();
	bool multipleFiles = ui->multipleFilesCheckBox->isChecked();
	bool useCurves = ui->useCurvesCheckBox->isChecked();
	QList<QPointF> fmPoints = m_freqPlotFm->getPoints();
	QList<QPointF> amPoints = m_freqPlotAm->getPoints();
	m_running = true;
	processFile(inputName, outputName,
				numChnls, modAmount,
				amAmount, mix, gain,
				resolution, hop, sidelobes,
				synthbw, bw,
				att, rel,
				maxJump, randomFreq,
				multipleFiles, useCurves, fmPoints, amPoints,
				threshold, useThreshold, minPeak);
	ui->processButton->setText(tr("Process"));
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
	ui->outputChannelsSpinBox->setValue(s.value("outputChannels", 4).toInt());
	ui->modAmountSpinBox->setValue(s.value("fmAmount", 5.0).toDouble());
	ui->amAmountSpinBox->setValue(s.value("amAmount", 0.0).toDouble());
	ui->mixSpinBox->setValue(s.value("mix", 90.0).toDouble());
	ui->gainSpinBox->setValue(s.value("gain", 0.0).toDouble());
	ui->resolutionSpinBox->setValue(s.value("resolution", 120.0).toDouble());
	ui->hopComboBox->setCurrentIndex(s.value("hop", 0).toInt());
	ui->sidelobesSpinBox->setValue(s.value("sidelobes", -75.0).toDouble());
	ui->thresholdCheckBox->setChecked(s.value("useThreshold", true).toBool());
	ui->thresholdSpinBox->setValue(s.value("threshold", -80.0).toDouble());
	ui->minPeakCheckBox->setChecked(s.value("useMinPeak", true).toBool());
	ui->minPeakSpinBox->setValue(s.value("minPeak", -120.0).toDouble());
	ui->bwCheckBox->setChecked(s.value("synthbw", true).toBool());
	ui->bwSpinBox->setValue(s.value("bw", 1.0).toDouble());
	ui->attSpinBox->setValue(s.value("att", 0.01).toDouble());
	ui->relSpinBox->setValue(s.value("rel", 0.01).toDouble());
	ui->maxJumpSpinBox->setValue(s.value("maxJump", 0.5).toDouble());
	ui->randomFreqSpinBox->setValue(s.value("randomFreq", 85.0).toDouble());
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
}

void MainWindow::writeSettings()
{
	qDebug() << "MainWindow::writeSettings";
	QSettings s("Cabrera", "SpatialProcessor");
	s.setValue("input", ui->inputLineEdit->text());
	s.setValue("output", ui->outputLineEdit->text());
	s.setValue("outputChannels", ui->outputChannelsSpinBox->value());
	s.setValue("fmAmount", ui->modAmountSpinBox->value());
	s.setValue("amAmount", ui->amAmountSpinBox->value());
	s.setValue("mix", ui->mixSpinBox->value());
	s.setValue("gain", ui->gainSpinBox->value());
	s.setValue("resolution", ui->resolutionSpinBox->value());
	s.setValue("hop", ui->hopComboBox->currentIndex());
	s.setValue("sidelobes", ui->sidelobesSpinBox->value());
	s.setValue("useThreshold", ui->thresholdCheckBox->isChecked());
	s.setValue("threshold", ui->thresholdSpinBox->value());
	s.setValue("useMinPeak", ui->minPeakCheckBox->isChecked());
	s.setValue("minPeak", ui->minPeakSpinBox->value());
	s.setValue("bw", ui->bwSpinBox->value());
	s.setValue("att", ui->attSpinBox->value());
	s.setValue("rel", ui->relSpinBox->value());
	s.setValue("synthbw", ui->bwCheckBox->isChecked());
	s.setValue("maxJump", ui->maxJumpSpinBox->value());
	s.setValue("randomFreq", ui->randomFreqSpinBox->value());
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
}

void MainWindow::processFile(QString inputName, QString outputName,
							 int numChnls, double modAmount,
							 double amAmount,
							 double mix, double gain,
							 double resolution, double hop, double sidelobes,
							 bool synthbw, double bw,
							 double att, double rel,
							 double maxJump, double randomFreq,
							 bool multipleFiles,
							 bool useCurves,
							 QList<QPointF> fmPoints,
							 QList<QPointF> amPoints,
							 double threshold, bool useThreshold,
							 double minPeak)
{
	//  qDebug() << "MainWindow::processFile() " <<  inputName << " "
	//       <<  outputName << " " << numChnls << modAmount;
	int numOscillators = 1024;
	int bufferSize = 512;
	double sampleRate = 44100;
	if (!QFile::exists(inputName)) {
		QMessageBox::critical(this, "Error",
							  "Could not find file.");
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
		FileSynth synth(sampleRate, 0, numChnls,
						inputName.toStdString(), outputName.toStdString(),
						numOscillators, 1, bufferSize, multipleFiles);
		synth.setParameter(Synth::SP_PARAM_RESOLUTION, resolution);
		synth.setParameter(Synth::SP_PARAM_HOP, hop);
		synth.setParameter(Synth::SP_PARAM_SIDELOBES, sidelobes);
		synth.setParameter(Synth::SP_PARAM_SYNTH_BW, synthbw);
		synth.setParameter(Synth::SP_PARAM_BW, bw);
		synth.setParameter(Synth::SP_PARAM_ATT_TIME, att);
		synth.setParameter(Synth::SP_PARAM_REL_TIME, rel);
		synth.setParameter(Synth::SP_PARAM_THRESHOLD, threshold);
		synth.setParameter(Synth::SP_PARAM_USE_THRESHOLD, useThreshold);
		synth.setParameter(Synth::SP_PARAM_MIN_PEAK, minPeak);

		synth.setParameter(Synth::SP_PARAM_FMDEPTH, modAmount);
		synth.setParameter(Synth::SP_PARAM_AMDEPTH,amAmount);
		synth.setParameter(Synth::SP_PARAM_MIX, mix);
		synth.setParameter(Synth::SP_PARAM_GAIN, gain);
		synth.setParameter(Synth::SP_PARAM_MAXJUMP, maxJump);
		synth.setParameter(Synth::SP_PARAM_RANDOMFREQ, randomFreq);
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
		//  TestFileSynth synth(ui->outputLineEdit->text().toStdString());
		clock_t startTime = clock();
		int ret = 0;
		long processed = 0;
		ui->progressBar->setValue(0);
		while (ret == 0 && m_running) {
			if (multipleFiles) {
				ret = synth.processBuffer();
			} else {
				ret = synth.processBufferInterleaved();
			}
			processed += ret;
			ui->progressBar->setValue(synth.percentageDone());
			qApp->processEvents();
			// winsize + 2*hopsize / buffer size (rounded upwards)
		}
		m_running = false;
		ui->processButton->setChecked(false);
#ifdef SP_STORE_INTERNAL_DATA
		InternalData d = synth.getAnalysisData();
		for (int i = 0; i < d.samples.size(); i++) {
			std::cout << d.samples[i] << " " << d.winsize[i] << " " << d.numRejected[i] << " " << d.maxAbsReassignment[i]
					  << " " << (d.minAbsReassignment[i] == 9999 ? 0 : d.minAbsReassignment[i])
					  << " " << d.avgReassignment[i] << " " << d.minReassignment[i]
					  << " " << d.maxReassignment[i] << std::endl;
		}

#endif
		qDebug() << "FileSynth::syntheziseFile() " << outputName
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

void MainWindow::runRt(bool run)
{
	//  qDebug() << "MainWindow::runRt " << run;
#ifdef SP_USEJACK
	if (run) {
		if (m_rtsynth == 0) {
			ui->runRtButton->setText("Stop Realtime");
			m_rtsynth = new RtSynth(1, ui->outputChannelsSpinBox->value());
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
#endif
}

