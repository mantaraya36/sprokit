#include "mainwindow_sprokit.h"
#include "ui_mainwindow_sprokit.h"
#include "configdialog.h"

#include <QMouseEvent>
#include <QDebug>
#include <QLabel>
#include <QFile>
#include <QMessageBox>
#include <QProgressBar>

#include <QDebug>

#include "filesynth.h"
#include "progressdialog.h"
#include "aboutdialog.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	m_valueLabel = new QLabel("hello");
	m_valueLabel->setWindowFlags(Qt::ToolTip);
	setMouseTracking (true);
	connect(ui->gainDial,SIGNAL(valueChanged(int)), SLOT(valueChanged(int)));
	connect(ui->preDelayDial,SIGNAL(valueChanged(int)), SLOT(valueChanged(int)));
	connect(ui->spreadDial,SIGNAL(valueChanged(int)), SLOT(valueChanged(int)));

	connect(ui->level1Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level2Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level3Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level4Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level5Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level6Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level7Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level8Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));

	connect(ui->mix1Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix2Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix3Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix4Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix5Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix6Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix7Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix8Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));

	connect(&valueHideTimer, SIGNAL(timeout()), SLOT(hideValue()));
	connect(ui->actionProcess_File, SIGNAL(triggered()), SLOT(processFile()));
	connect(ui->actionAbout_Sprokit, SIGNAL(triggered()), SLOT(aboutSprokit()));
	connect(ui->actionConfiguration,SIGNAL(triggered()),SLOT(openConfiguration()));
	connect(ui->actionQuit,SIGNAL(triggered()),SLOT(close()));
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::openConfiguration()
{
	ConfigDialog dialog;
	dialog.exec();
}

void MainWindow::valueChanged(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number(value));
	valueHideTimer.start(1000);
}

void MainWindow::levelChange(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number((18.0 * value/100.0) - 12.0) + "dB");
	valueHideTimer.start(1000);
}

void MainWindow::mixChange(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number(value) + "%");
	valueHideTimer.start(1000);
}

void MainWindow::hideValue()
{
	m_valueLabel->hide();
}

void MainWindow::cancelRun()
{
	m_running = false;
}

void MainWindow::processFile()
{
	SprokitParameters params = getCurrentParameters();
	processFile(params);
}

void MainWindow::processFile(SprokitParameters &params)
{
	qDebug() << "MainWindow::processFile() " <<  params.inputName << " "
			 <<  params.outputName << " " << params.numChnls << params.modAmount;
	int numOscillators = 1024;
	int bufferSize = 512;
	double sampleRate = 44100;
	if (!QFile::exists(params.inputName)) {
		QMessageBox::critical(this, "Error",
							  tr("Could not find file:\%1").arg(params.inputName));
		return;
	}
	ProgressDialog d;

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
		d.show();
		int numFileChannels = FileSynth::getNumChannels(params.inputName.toStdString());
		clock_t startTime = clock();
		d.setProgressPercentage(0);
		connect(&d, SIGNAL(rejected()), SLOT(cancelRun()));
		m_running = true;
		for(int channelIndex = 0; channelIndex < numFileChannels; channelIndex++) {
			std::string outFileName;
			if (numFileChannels == 1) {
				outFileName = params.outputName.toStdString();
			} else {
				outFileName = params.outputName.insert(params.outputName.lastIndexOf("."),
												"-" + QString::number(channelIndex)).toStdString();
			}
			FileSynth synth(sampleRate, channelIndex, params.numChnls,
							params.inputName.toStdString(),
							outFileName,
							numOscillators, 0, bufferSize, params.separateOutFiles);
			synth.setParameter(Synth::SP_PARAM_RESOLUTION, params.resolution);
			synth.setParameter(Synth::SP_PARAM_HOP, params.hop);
			synth.setParameter(Synth::SP_PARAM_SIDELOBES, params.sidelobes);
			synth.setParameter(Synth::SP_PARAM_SYNTH_BW, params.synthbw);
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

			synth.setParameter(Synth::SP_PARAM_FMDEPTH, params.modAmount);
			synth.setParameter(Synth::SP_PARAM_AMDEPTH,params.amAmount);
			synth.setParameter(Synth::SP_PARAM_MIX, params.mix);
			synth.setParameter(Synth::SP_PARAM_PREDELAY, params.predelay);
			synth.setParameter(Synth::SP_PARAM_GAIN, params.gain);
			synth.setParameter(Synth::SP_PARAM_FMMAXJUMP, params.fmMaxJump);
			synth.setParameter(Synth::SP_PARAM_FMRANDOMFREQ, params.fmRandomFreq);
			synth.setParameter(Synth::SP_PARAM_AMMAXJUMP, params.amMaxJump);
			synth.setParameter(Synth::SP_PARAM_AMRANDOMFREQ, params.amRandomFreq);
			synth.setParameter(Synth::SP_PARAM_RANDOFFSET, params.randOffset);
			synth.setParameter(Synth::SP_PARAM_DECORR, params.decorrelation);
			QList<ModBreakpoint> fmPoints_;
			QList<ModBreakpoint> amPoints_;
			if (params.useCurves) {
				foreach (QPointF bp, params.fmPoints) {
					ModBreakpoint bp_;
					bp_.frequency = bp.x();
					bp_.modulation = bp.y();
					fmPoints_ << bp_;
				}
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


SprokitParameters MainWindow::getCurrentParameters()
{
	SprokitParameters params;
	//	params.inputName;
	//	params.outputName;
	//	params.numChnls;
	//	params.modAmount;
	//	params.amAmount;
	//	params.mix;
	//	params.predelay;
	//	params.gain;
	//	params.resolution;
	//	params.hop;
	//	params.sidelobes;
	//	params.synthbw;
	//	params.bw;
	//	params.att;
	//	params.rel;
	//	params.fmMaxJump;
	//	params.fmRandomFreq;
	//	params.amMaxJump;
	//	params.amRandomFreq;
	//	params.separateOutFiles;
	//	params.useCurves;
	//	params.fmPoints;
	//	params.amPoints;
	//	params.adaptiveThreshold;
	//	params.useThreshold;
	//	params.thAdjust;
	//	params.minPeak;
	//	params.driftFactor;
	//	params.maxAmpChange;
	//	params.randOffset;
	//	params.decorrelation;
	//	params.useVectorDistance;
	//	params.trackMemory;
	return params;
}

void MainWindow::aboutSprokit()
{
	AboutDialog about;
	about.exec();
}

void MainWindow::setPreset(SprokitParameters newParams)
{
	//	params.inputName;
	//	params.outputName;
	//	params.numChnls;
	//	params.modAmount;
	//	params.amAmount;
	//	params.mix;
	//	params.predelay;
	//	params.gain;
	//	params.resolution;
	//	params.hop;
	//	params.sidelobes;
	//	params.synthbw;
	//	params.bw;
	//	params.att;
	//	params.rel;
	//	params.fmMaxJump;
	//	params.fmRandomFreq;
	//	params.amMaxJump;
	//	params.amRandomFreq;
	//	params.separateOutFiles;
	//	params.useCurves;
	//	params.fmPoints;
	//	params.amPoints;
	//	params.adaptiveThreshold;
	//	params.useThreshold;
	//	params.thAdjust;
	//	params.minPeak;
	//	params.driftFactor;
	//	params.maxAmpChange;
	//	params.randOffset;
	//	params.decorrelation;
	//	params.useVectorDistance;
	//	params.trackMemory;
}
