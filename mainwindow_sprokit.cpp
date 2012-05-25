#include "mainwindow_sprokit.h"
#include "ui_mainwindow_sprokit.h"
#include "configdialog.h"

#include <QMouseEvent>
#include <QDebug>
#include <QLabel>
#include <QFile>
#include <QMessageBox>
#include <QSettings>

#include <QDebug>

#include "filesynth.h"
#include "progressdialog.h"
#include "processdialog.h"
#include "aboutdialog.h"

MainWindow_Sprokit::MainWindow_Sprokit(QWidget *parent) :
    QMainWindow(parent),
	ui(new Ui::MainWindow_Sprokit)
{
	ui->setupUi(this);
	m_valueLabel = new QLabel("hello");
	m_valueLabel->setWindowFlags(Qt::ToolTip);
	m_valueLabel->setMinimumWidth(50);

	setMouseTracking (true);
	connect(ui->gainDial,SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));
	connect(ui->preDelayDial,SIGNAL(valueChanged(int)), SLOT(valueChanged(int)));
	connect(ui->spreadDial,SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));

	connect(ui->level1Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level2Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level3Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level4Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level5Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level6Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level7Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level8Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));

	connect(ui->mix1Slider, SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));
	connect(ui->mix2Slider, SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));
	connect(ui->mix3Slider, SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));
	connect(ui->mix4Slider, SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));
	connect(ui->mix5Slider, SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));
	connect(ui->mix6Slider, SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));
	connect(ui->mix7Slider, SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));
	connect(ui->mix8Slider, SIGNAL(valueChanged(int)), SLOT(percentageChange(int)));

	connect(ui->densitySlider, SIGNAL(valueChanged(int)), SLOT(setDensity(int)));
	connect(ui->resolutionSlider, SIGNAL(valueChanged(int)), SLOT(setResolution(int)));
	connect(ui->smearingSlider, SIGNAL(valueChanged(int)), SLOT(setTimeSmearing(int)));

	connect(&valueHideTimer, SIGNAL(timeout()), SLOT(hideValue()));

	connect(ui->actionProcess_File, SIGNAL(triggered()), SLOT(process()));
	connect(ui->actionConfigure,SIGNAL(triggered()),SLOT(openConfiguration()));
	connect(ui->actionQuit,SIGNAL(triggered()),SLOT(close()));
	connect(ui->actionAbout_Sprokit, SIGNAL(triggered()), SLOT(aboutSprokit()));
	connect(ui->actionReset_all_settings, SIGNAL(triggered()), SLOT(resetSettings()));
	connect(ui->actionOpen_Presets, SIGNAL(triggered()),SLOT(openPresets()));

	readSettings();
	m_valueLabel->hide();
	m_presetDialog = new SprokitPresetsWidget(this, &m_presets); // must create after readSettings()
	m_presetDialog->setWindowFlags(m_presetDialog->windowFlags() | Qt::Window);
	m_presetDialog->setWindowModality(Qt::ApplicationModal);
	connect(m_presetDialog, SIGNAL(applyPreset(QByteArray)), SLOT(setPresetData(QByteArray)));
}

MainWindow_Sprokit::~MainWindow_Sprokit()
{
	writeSettings();
	delete m_presetDialog;
	delete ui;
}

void MainWindow_Sprokit::openConfiguration()
{
	ConfigDialog dialog;
	dialog.setParameters(m_params);
	if (dialog.exec() == QDialog::Accepted) {
		SprokitParameters params = dialog.getParameters();

		m_params.fmAmount = params.fmAmount;
		m_params.fmMaxJump = params.fmMaxJump;
		m_params.fmRandomFreq = params.fmRandomFreq;
		m_params.fmPoints = params.fmPoints;
		m_params.fmFreqDependence = params.fmFreqDependence;
		m_params.amAmount = params.amAmount;
		m_params.amMaxJump = params.amMaxJump;
		m_params.amRandomFreq = params.amRandomFreq;
		m_params.amPoints = params.amPoints;
		m_params.amFreqDependence = params.amFreqDependence;
		m_params.bw = params.bw;
		m_params.randOffset = params.randOffset;
		m_params.resolution = params.resolution;
		m_params.sidelobes = params.sidelobes;
		m_params.hop = params.hop;
		m_params.att = params.att;
		m_params.rel = params.rel;
		m_params.driftFactor = params.driftFactor;
		m_params.useMinPeak = params.useMinPeak;
		m_params.minPeak = params.minPeak;
		m_params.maxAmpChange = params.maxAmpChange;
		m_params.adaptiveThreshold = params.adaptiveThreshold;
		m_params.useThreshold = params.useThreshold;
		m_params.thAdjust = params.thAdjust;
		m_params.useVectorDistance = params.useVectorDistance;
		m_params.trackMemory = params.trackMemory;
		m_params.transientThreshold = params.transientThreshold;

		ui->densitySlider->setValue(params.thAdjust);
		ui->resolutionSlider->setValue(params.resolution);
		ui->smearingSlider->setValue(params.att*1000.0);
	}
}

void MainWindow_Sprokit::openPresets()
{
	QByteArray serialPreset;
	QDataStream st(&serialPreset, QIODevice::WriteOnly);
	SprokitParameters params = m_params;
	params.inputName = m_inputFile;
	params.separateOutFiles = !m_singleFile;
	QVector<double> mix;
	mix << ui->mix1Slider->value()/100.0 << ui->mix2Slider->value()/100.0
		<< ui->mix3Slider->value()/100.0 << ui->mix4Slider->value()/100.0
		<< ui->mix5Slider->value()/100.0 << ui->mix6Slider->value()/100.0
		<< ui->mix7Slider->value()/100.0 << ui->mix8Slider->value()/100.0;
	params.mix = m_params.mix = mix;
	QVector<double> trim;
	trim << pow(10, ui->level1Slider->value()/(10.0 * 20))
		 << pow(10, ui->level2Slider->value()/(10.0 * 20))
		 << pow(10, ui->level3Slider->value()/(10.0 * 20))
		 << pow(10, ui->level4Slider->value()/(10.0 * 20))
		 << pow(10, ui->level5Slider->value()/(10.0 * 20))
		 << pow(10, ui->level6Slider->value()/(10.0 * 20))
		 << pow(10, ui->level7Slider->value()/(10.0 * 20))
		 << pow(10, ui->level8Slider->value()/(10.0 * 20));
	params.trim = m_params.trim = trim;
	params.gain = ui->gainDial->value() / 100.0;
	params.numChnls = ui->numChannelsComboBox->currentText().toInt();
	params.predelay = ui->preDelayDial->value();
	params.decorrelation = ui->spreadDial->value() / 100.0;

	st << params;

	m_presetDialog->setCurrentData(serialPreset);
	m_presetDialog->show();
	m_presetDialog->raise();
}

void MainWindow_Sprokit::valueChanged(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number(value));
	valueHideTimer.start(1000);
}

void MainWindow_Sprokit::levelChange(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number(value/10.0) + "dB");
	valueHideTimer.start(1000);
}

void MainWindow_Sprokit::percentageChange(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number(value) + "%");
	valueHideTimer.start(1000);
}

void MainWindow_Sprokit::hideValue()
{
	m_valueLabel->hide();
}

void MainWindow_Sprokit::cancelRun()
{
	m_running = false;
}

void MainWindow_Sprokit::process()
{
	SprokitParameters params = getCurrentParameters();
	ProcessDialog d(this, m_inputFile, m_singleFile);
	if (d.exec() == QDialog::Accepted) {
		params.inputName = m_inputFile = d.inputFilename();
		m_singleFile = d.singleFile();
		QVector<double> mix;
		mix << ui->mix1Slider->value()/100.0 << ui->mix2Slider->value()/100.0
			<< ui->mix3Slider->value()/100.0 << ui->mix4Slider->value()/100.0
			<< ui->mix5Slider->value()/100.0 << ui->mix6Slider->value()/100.0
			<< ui->mix7Slider->value()/100.0 << ui->mix8Slider->value()/100.0;
		params.mix = m_params.mix = mix;
		QVector<double> trim;
		trim << pow(10, ui->level1Slider->value()/(10.0 * 20))
			 << pow(10, ui->level2Slider->value()/(10.0 * 20))
			 << pow(10, ui->level3Slider->value()/(10.0 * 20))
			 << pow(10, ui->level4Slider->value()/(10.0 * 20))
			 << pow(10, ui->level5Slider->value()/(10.0 * 20))
			 << pow(10, ui->level6Slider->value()/(10.0 * 20))
			 << pow(10, ui->level7Slider->value()/(10.0 * 20))
			 << pow(10, ui->level8Slider->value()/(10.0 * 20));
		params.trim = m_params.trim = trim;
		params.separateOutFiles = !m_singleFile;
		process(params);
	}
}

void MainWindow_Sprokit::process(SprokitParameters &params)
{
	int numOscillators = 1024;
	int bufferSize = 512;
	double sampleRate = 44100;

	if (!QFile::exists(params.inputName)) {
		QMessageBox::critical(this, "Error",
							  tr("Could not find file:\%1").arg(params.inputName));
		return;
	}
	if (params.inputName.endsWith(".sdif", Qt::CaseInsensitive)) {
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
		ProgressDialog d;
		int numFileChannels = FileSynth::getNumChannels(params.inputName.toStdString());
		//		params.outputName;
		params.numChnls = ui->numChannelsComboBox->currentText().toInt();
		params.predelay = ui->preDelayDial->value();
		params.gain = ui->gainDial->value() / 100.0;
		params.decorrelation = ui->spreadDial->value();
		clock_t startTime = clock();
		d.show();
		d.setProgressPercentage(0);
		connect(&d, SIGNAL(rejected()), SLOT(cancelRun()));
		m_running = true;
		for(int channelIndex = 0; channelIndex < numFileChannels; channelIndex++) {
			params.outputName = params.inputName;
			if (numFileChannels == 1) {
				params.outputName.insert(params.outputName.lastIndexOf("."),
										 "_SP");
			} else {
				params.outputName.insert(params.outputName.lastIndexOf("."),
										 "_SP-" + QString::number(channelIndex));
			}
			FileSynth synth(sampleRate, channelIndex, params.numChnls,
							params.inputName.toStdString(),
							params.outputName.toStdString(),
							numOscillators, 0, bufferSize, params.separateOutFiles);
			synth.setParameter(Synth::SP_PARAM_RESOLUTION, params.resolution);
			synth.setParameter(Synth::SP_PARAM_HOP, params.hop);
			synth.setParameter(Synth::SP_PARAM_SIDELOBES, params.sidelobes);
			synth.setParameter(Synth::SP_PARAM_BW, params.bw);
			synth.setParameter(Synth::SP_PARAM_ATT_TIME, params.att);
			synth.setParameter(Synth::SP_PARAM_REL_TIME, params.rel);
			synth.setParameter(Synth::SP_PARAM_ADAPTIVE_THRESHOLD, params.adaptiveThreshold);
			synth.setParameter(Synth::SP_PARAM_USE_THRESHOLD, params.useThreshold);
			synth.setParameter(Synth::SP_PARAM_TH_ADJUST, params.thAdjust);
			synth.setParameter(Synth::SP_PARAM_MIN_PEAK, params.minPeak);
			synth.setParameter(Synth::SP_PARAM_DRIFT_FACTOR, params.driftFactor);
			synth.setParameter(Synth::SP_PARAM_MAX_AMP_CHANGE, params.maxAmpChange);
			synth.setParameter(Synth::SP_PARAM_VECTOR_DISTANCE, params.useVectorDistance);
			synth.setParameter(Synth::SP_PARAM_TRACK_BIAS, params.trackMemory);
			synth.setParameter(Synth::SP_PARAM_TRANSIENT_TH, params.transientThreshold);

			synth.setParameter(Synth::SP_PARAM_FMDEPTH, params.fmAmount);
			synth.setParameter(Synth::SP_PARAM_AMDEPTH,params.amAmount);
			synth.setParameter(Synth::SP_PARAM_PREDELAY, params.predelay);
			synth.setParameter(Synth::SP_PARAM_GAIN, params.gain);
			synth.setParameter(Synth::SP_PARAM_FMMAXJUMP, params.fmMaxJump);
			synth.setParameter(Synth::SP_PARAM_FMRANDOMFREQ, params.fmRandomFreq);
			synth.setParameter(Synth::SP_PARAM_AMMAXJUMP, params.amMaxJump);
			synth.setParameter(Synth::SP_PARAM_AMRANDOMFREQ, params.amRandomFreq);
			synth.setParameter(Synth::SP_PARAM_RANDOFFSET, params.randOffset);
			synth.setParameter(Synth::SP_PARAM_DECORR, params.decorrelation);
			for (int i = 0; i < params.numChnls; i++) {
				synth.setMix(i, params.mix[i]);
			}
			for (int i = 0; i < params.numChnls; i++) {
				synth.setTrim(i, params.trim[i]);
			}

			QList<ModBreakpoint> fmPoints_;
			QList<ModBreakpoint> amPoints_;
			if (params.amFreqDependence) {
				foreach (QPointF bp, params.amPoints) {
					ModBreakpoint bp_;
					bp_.frequency = bp.x();
					bp_.modulation = bp.y();
					amPoints_ << bp_;
				}
			} else {
				ModBreakpoint bp;
				bp.modulation = 1.0;
				bp.frequency = 0.0;
				amPoints_ << bp;
				bp.frequency = 22050.0;
				amPoints_ << bp;
			}
			if (params.fmFreqDependence) {
				foreach (QPointF bp, params.fmPoints) {
					ModBreakpoint bp_;
					bp_.frequency = bp.x();
					bp_.modulation = bp.y();
					fmPoints_ << bp_;
				}
			} else {
				ModBreakpoint bp;
				bp.modulation = 1.0;
				bp.frequency = 0.0;
				fmPoints_ << bp;
				bp.frequency = 22050.0;
				fmPoints_ << bp;
			}

			synth.setFmModBreakpoints(fmPoints_);
			synth.setAmModBreakpoints(amPoints_);

			//		std::vector<std::vector<double> > matrix = getModulationMatrix();

			qDebug() << "---START---";
			int ret = 0;
			while (ret == 0 && m_running) {
				if (params.separateOutFiles) {
					ret = synth.processBuffer();
				} else {
					ret = synth.processBufferInterleaved();
				}
				int done = 100*(channelIndex + (synth.percentageDone()/100.0))/(double) numFileChannels;
				d.setProgressPercentage(done);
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
		qDebug() << "---END---";
		qDebug() << " " << params.outputName
				  << " process time:" << (clock() - startTime)/(double) CLOCKS_PER_SEC
				  << " secs.";
	}
	//  qDebug() << "MainWindow::process() finished.";
}


SprokitParameters MainWindow_Sprokit::getCurrentParameters()
{
	return m_params;
}

void MainWindow_Sprokit::writeSettings()
{
	qDebug() << "MainWindow::writeSettings";
	QSettings s("Cabrera", "Sprokit");
	s.setValue("inputFile", m_inputFile);
	s.setValue("singleFile", m_singleFile);

	s.setValue("fmAmount", m_params.fmAmount);
	s.setValue("fmMaxJump", m_params.fmMaxJump);
	s.setValue("fmRandomFreq", m_params.fmRandomFreq);
	QByteArray fmar;
	QDataStream fmst(&fmar, QIODevice::ReadWrite);
	fmst << m_params.fmPoints;
	s.setValue("fmPoints",  fmar);
	s.setValue("fmFreqDependence", m_params.fmFreqDependence);
	s.setValue("amAmount", m_params.amAmount);
	s.setValue("amMaxJump", m_params.amMaxJump);
	s.setValue("amRandomFreq", m_params.amRandomFreq);
	QByteArray amar;
	QDataStream amst(&amar, QIODevice::ReadWrite);
	amst << m_params.amPoints;
	s.setValue("amPoints", amar);
	s.setValue("amFreqDependence", m_params.amFreqDependence);
	s.setValue("bw", m_params.bw);
	s.setValue("randOffset", m_params.randOffset);
	s.setValue("resolution", m_params.resolution);
	s.setValue("sidelobes", m_params.sidelobes);
	s.setValue("hop", m_params.hop);
	s.setValue("att", m_params.att);
	s.setValue("rel", m_params.rel);
	s.setValue("driftFactor", m_params.driftFactor);
	s.setValue("minPeak", m_params.minPeak);
	s.setValue("maxAmpChange", m_params.maxAmpChange);
	s.setValue("adaptiveThreshold", m_params.adaptiveThreshold);
	s.setValue("useThreshold", m_params.useThreshold);
	s.setValue("thAdjust", m_params.thAdjust);
	s.setValue("useVectorDistance", m_params.useVectorDistance);
	s.setValue("trackMemory", m_params.trackMemory);
	s.setValue("transientThreshold", m_params.transientThreshold);

	QByteArray mixar = "";
	QDataStream mixst(&mixar, QIODevice::ReadWrite);
	mixst << m_params.mix;
	s.setValue("mix", mixar);
	QByteArray trimar;
	QDataStream trimst(&trimar, QIODevice::ReadWrite);
	trimst << m_params.trim;
	s.setValue("trim", trimar);

	QByteArray presetsar;
	QDataStream presetsst(&presetsar, QIODevice::ReadWrite);
	presetsst << m_presets;
	s.setValue("presets", presetsar);

	s.setValue("numChannels", ui->numChannelsComboBox->currentText().toInt());
	s.setValue("preDelay", ui->preDelayDial->value());
	s.setValue("gain", ui->gainDial->value() / 100.0);
	s.setValue("spread", ui->spreadDial->value());

}

void MainWindow_Sprokit::readSettings()
{
	QSettings s("Cabrera", "Sprokit");
	m_inputFile = s.value("inputFile").toString();
	m_singleFile = s.value("singleFile").toBool();


	m_params.fmAmount = s.value("fmAmount", 0.01).toDouble();
	m_params.fmMaxJump = s.value("fmMaxJump", 0.5).toDouble();
	m_params.fmRandomFreq = s.value("fmRandomFreq", 25).toDouble();
	QByteArray ar;
	if (s.contains("fmPoints")) {
		ar = s.value("fmPoints").toByteArray();
		QDataStream fmPoints(ar);
		fmPoints >> m_params.fmPoints;
	}
	m_params.fmFreqDependence = s.value("fmFreqDependence", false).toBool();
	m_params.amAmount = s.value("amAmount", 0.0).toDouble();
	m_params.amMaxJump = s.value("amMaxJump", 0.5).toDouble();
	m_params.amRandomFreq = s.value("amRandomFreq", 30).toDouble();
	if (s.contains("amPoints")) {
		ar = s.value("amPoints").toByteArray();
		QDataStream amPoints(ar);
		amPoints >> m_params.amPoints;
	}
	m_params.amFreqDependence = s.value("amFreqDependence", false).toBool();
	m_params.bw = s.value("bw", 1.0).toDouble();
	m_params.randOffset = s.value("randOffset", 1.0).toDouble();
	m_params.resolution = s.value("resolution", 40).toDouble();
	m_params.sidelobes = s.value("sidelobes", -60).toDouble();
	m_params.hop = s.value("hop", -1).toDouble();
	m_params.att = s.value("att", 0.01).toDouble();
	m_params.rel = s.value("rel", 0.01).toDouble();
	m_params.driftFactor = s.value("driftFactor", 0.1).toDouble();
	m_params.minPeak = s.value("minPeak", -90).toDouble();
	m_params.maxAmpChange = s.value("maxAmpChange", 40).toDouble();
	m_params.adaptiveThreshold = s.value("adaptiveThreshold", true).toBool();
	m_params.useThreshold = s.value("useThreshold", true).toBool();
	m_params.thAdjust = s.value("thAdjust", -30.0).toDouble();
	m_params.useVectorDistance = s.value("useVectorDistance", true).toBool();
	m_params.trackMemory = s.value("trackMemory", 0.0).toDouble();
	m_params.transientThreshold = s.value("transientThreshold", 1.0).toDouble();

	m_params.mix.resize(8);
	m_params.mix.fill(1.0);
	if (s.contains("mix")) {
		ar = s.value("mix").toByteArray();
		QDataStream mix(ar);
		mix >> m_params.mix;
	}

	m_params.trim.resize(8);
	m_params.trim.fill(0.0);
	if (s.contains("trim")) {
		QDataStream trim(s.value("trim").toByteArray());
		trim >> m_params.trim;
	}
	m_presets.clear();
	if (s.contains("presets")) {
		QDataStream p(s.value("presets").toByteArray());
		p >> m_presets;
	}

	m_params.numChnls = s.value("numChannels", 2).toInt();
	m_params.predelay = s.value("preDelay", 0).toDouble();
	m_params.gain = s.value("gain", 1).toDouble();
	m_params.decorrelation = s.value("spread", 1).toDouble();

	setGuiFromParams();
}

void MainWindow_Sprokit::aboutSprokit()
{
	AboutDialog about;
	about.exec();
}

void MainWindow_Sprokit::setGuiFromParams()
{
	ui->numChannelsComboBox->setCurrentIndex(
				ui->numChannelsComboBox->findText(QString::number(m_params.numChnls)));
	ui->preDelayDial->setValue(m_params.predelay);
	ui->gainDial->setValue(m_params.gain * 100.0);
	ui->spreadDial->setValue(m_params.decorrelation * 100.0);

	ui->densitySlider->setValue(m_params.thAdjust);
	ui->resolutionSlider->setValue(m_params.resolution);
	ui->smearingSlider->setValue(m_params.att * 1000.0);

	ui->mix1Slider->setValue(ceil(m_params.mix[0] * 100));
	ui->mix2Slider->setValue(ceil(m_params.mix[1] * 100));
	ui->mix3Slider->setValue(ceil(m_params.mix[2] * 100));
	ui->mix4Slider->setValue(ceil(m_params.mix[3] * 100));
	ui->mix5Slider->setValue(ceil(m_params.mix[4] * 100));
	ui->mix6Slider->setValue(ceil(m_params.mix[5] * 100));
	ui->mix7Slider->setValue(ceil(m_params.mix[6] * 100));
	ui->mix8Slider->setValue(ceil(m_params.mix[7] * 100));
	ui->level1Slider->setValue(ceil(20.0 * log10(m_params.trim[0])));
	ui->level2Slider->setValue(ceil(20.0 * log10(m_params.trim[1])));
	ui->level3Slider->setValue(ceil(20.0 * log10(m_params.trim[2])));
	ui->level4Slider->setValue(ceil(20.0 * log10(m_params.trim[3])));
	ui->level5Slider->setValue(ceil(20.0 * log10(m_params.trim[4])));
	ui->level6Slider->setValue(ceil(20.0 * log10(m_params.trim[5])));
	ui->level7Slider->setValue(ceil(20.0 * log10(m_params.trim[6])));
	ui->level8Slider->setValue(ceil(20.0 * log10(m_params.trim[7])));
}

void MainWindow_Sprokit::setPresetData(QByteArray data)
{
	QDataStream inStream(&data, QIODevice::ReadOnly);
	inStream >> m_params;
	setGuiFromParams();
}

void MainWindow_Sprokit::resetSettings()
{
	m_params = SprokitParameters();
	setGuiFromParams();
}

void MainWindow_Sprokit::setDensity(int val)
{
	m_params.thAdjust = val;
}

void MainWindow_Sprokit::setResolution(int val)
{
	m_params.resolution = val;
}

void MainWindow_Sprokit::setTimeSmearing(int val)
{
	m_params.att = val/1000.0;
	m_params.rel = val/1000.0;
}
