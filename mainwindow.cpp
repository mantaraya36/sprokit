
#include <QSettings>
#include <QDebug>
#include <QFileDialog>

#include "mainwindow.h"
#include "sdifsynth.h"
#include "audiofilesynth.h"
#include "testfilesynth.h"
#include "ui_mainwindow.h"

#ifdef SP_USE_JACK
#include "rtsynth.h"
#endif


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
  ui->setupUi(this);
  connect(ui->processButton, SIGNAL(released()),
          this, SLOT(process()));
  connect(ui->browseInputButton, SIGNAL(released()),
          this, SLOT(browseInput()));
  connect(ui->browseOutputButton, SIGNAL(released()),
          this, SLOT(browseOutput()));
  connect(ui->runRtButton, SIGNAL(toggled(bool)),
          this, SLOT(runRt(bool)));
  readSettings();
#ifdef SP_USEJACK
  m_rtsynth = 0;
#else
  ui->runRtButton->hide();
#endif
}

MainWindow::~MainWindow()
{
  writeSettings();
  delete ui;
}

void MainWindow::process()
{
  qDebug() << "MainWindow::process()";
  int sampleRate = 44100;
  int numChnls = ui->outputChannelsSpinBox->value();
  int numOscillators = 1024;
  int bufferSize = 128;
  QString inputName = ui->inputLineEdit->text();
  QString outputName = ui->outputLineEdit->text();
  double modAmount = ui->modAmountSpinBox->value();
  if (inputName.endsWith(".sdif", Qt::CaseInsensitive)) {
    SdifSynth synth(sampleRate, 1, numChnls, inputName.toStdString(),
                    outputName.toStdString(), numOscillators,
                    1, bufferSize);
    synth.setPmModulationDepth(ui->modAmountSpinBox->value()/100.0);
    //  TestFileSynth synth(ui->outputLineEdit->text().toStdString());
    synth.syntheziseFile();
  }
  else { // Try to open as soundfile
    AudioFileSynth synth(sampleRate, -1, numChnls, inputName.toStdString(),
                    outputName.toStdString(), numOscillators,
                    1, bufferSize);
    synth.setPmModulationDepth(ui->modAmountSpinBox->value()/100.0);
    //  TestFileSynth synth(ui->outputLineEdit->text().toStdString());
    synth.syntheziseFile();
  }
  qDebug() << "MainWindow::process() finished.";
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
}

void MainWindow::writeSettings()
{
  qDebug() << "MainWindow::writeSettings";
  QSettings s("Cabrera", "SpatialProcessor");
  s.setValue("input", ui->inputLineEdit->text());
  s.setValue("output", ui->outputLineEdit->text());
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
