#include "configdialog.h"
#include "ui_configdialog.h"

#include "frequencyplot.h"
#include <QPushButton>

ConfigDialog::ConfigDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ConfigDialog)
{
	ui->setupUi(this);
	m_amFreqPlot = new FrequencyPlot();
	ui->amFreqDepBox->layout()->addWidget(m_amFreqPlot);
	m_fmFreqPlot = new FrequencyPlot();
	ui->fmFreqDepBox->layout()->addWidget(m_fmFreqPlot);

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
}

ConfigDialog::~ConfigDialog()
{
	delete ui;
}

SprokitParameters ConfigDialog::getParameters()
{
	SprokitParameters params;
	params.numChnls;
	params.separateOutFiles;
	params.mix;
	params.predelay;
	params.gain;
	params.decorrelation;

	params.fmAmount = ui->fmDepthSlider->value() / 100.0;
	params.fmMaxJump = ui->fmMaxJumpSlider->value() / 100.0;
	params.fmRandomFreq = ui->fmChangeRateSlider->value();
	params.fmFreqDependence = ui->fmFreqDepBox->isChecked();
	params.fmPoints = m_fmFreqPlot->getPoints();
	params.amAmount = ui->amDepthSlider->value() / 100.0;
	params.amMaxJump = ui->amMaxJumpSlider->value() / 100.0;
	params.amRandomFreq = ui->amChangeRateSlider->value();
	params.amFreqDependence = ui->amFreqDepBox->isChecked();
	params.amPoints = m_amFreqPlot->getPoints();

	params.resolution = ui->resolutionSpinBox->value();
	params.hop = ui->hopComboBox->itemData(ui->hopComboBox->currentIndex(),
										   Qt::UserRole).toDouble();
	params.sidelobes = ui->sidelobesSpinBox->value();
	params.bw = ui->bwSpinBox->value();
	params.att = ui->attSpinBox->value();
	params.rel = ui->relSpinBox->value();
	params.adaptiveThreshold = ui->adaptiveCheckBox->isChecked();
	params.useThreshold = ui->thresholdCheckBox->isChecked();
	params.thAdjust = ui->thresholdSpinBox->value();
	params.useMinPeak = ui->minPeakCheckBox->isChecked();
	params.minPeak = ui->minPeakSpinBox->value();
	params.driftFactor = ui->driftFactorSpinBox->value() / 100.0;
	params.randOffset = ui->offsetSpinBox->value();
	params.useVectorDistance = ui->vectorDistanceCheckBox->isChecked();
	params.maxAmpChange = ui->maxAmpChangeSpinBox->value();
	params.trackMemory = ui->trackMemoryDoubleSpinBox->value();
	params.transientThreshold = ui->transientThresholdSpinBox->value();
	return params;
}

void ConfigDialog::setParameters(SprokitParameters &params)
{
	ui->fmDepthSlider->setValue(params.fmAmount*100);
	ui->fmMaxJumpSlider->setValue(params.fmMaxJump * 100);
	ui->fmChangeRateSlider->setValue(params.fmRandomFreq);
	ui->fmFreqDepBox->setChecked(params.fmFreqDependence);
	m_fmFreqPlot->setPoints(params.fmPoints);

	ui->amDepthSlider->setValue(params.amAmount*100);
	ui->amMaxJumpSlider->setValue(params.amMaxJump*100);
	ui->amChangeRateSlider->setValue(params.amRandomFreq);
	ui->amFreqDepBox->setChecked(params.amFreqDependence);
	m_amFreqPlot->setPoints(params.amPoints);

	ui->resolutionSpinBox->setValue(params.resolution);
	ui->hopComboBox->setCurrentIndex(ui->hopComboBox->findData(params.hop));
	ui->sidelobesSpinBox->setValue(params.sidelobes);
	ui->bwSpinBox->setValue(params.bw);
	ui->attSpinBox->setValue(params.att);
	ui->relSpinBox->setValue(params.rel);
	ui->adaptiveCheckBox->setChecked(params.adaptiveThreshold);
	ui->thresholdCheckBox->setChecked(params.useThreshold);
	ui->thresholdSpinBox->setValue(params.thAdjust);
	ui->minPeakCheckBox->setChecked(params.useMinPeak);
	ui->minPeakSpinBox->setValue(params.minPeak);
	ui->driftFactorSpinBox->setValue(params.driftFactor* 100.0);
	ui->offsetSpinBox->setValue(params.randOffset);
	ui->vectorDistanceCheckBox->setChecked(params.useVectorDistance);
	ui->maxAmpChangeSpinBox->setValue(params.maxAmpChange);
	ui->trackMemoryDoubleSpinBox->setValue(params.trackMemory);
	ui->transientThresholdSpinBox->setValue(params.transientThreshold);
}
