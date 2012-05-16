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

}

ConfigDialog::~ConfigDialog()
{
	delete ui;
}
