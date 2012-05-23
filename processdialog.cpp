
#include <QFileDialog>

#include "processdialog.h"
#include "ui_processdialog.h"


ProcessDialog::ProcessDialog(QWidget *parent, QString inputFile, bool singleFile) :
    QDialog(parent),
    ui(new Ui::ProcessDialog)
{
	ui->setupUi(this);
	ui->inputFileLineEdit->setText(inputFile);
	ui->singleFileCheckBox->setChecked(singleFile);
	connect(ui->browseButton,SIGNAL(clicked()), SLOT(browseFile()));
}

ProcessDialog::~ProcessDialog()
{
	delete ui;
}

QString ProcessDialog::inputFilename()
{
	return ui->inputFileLineEdit->text();
}

bool ProcessDialog::singleFile()
{
	return ui->singleFileCheckBox->isChecked();
}

void ProcessDialog::browseFile()
{
	QString inputFile = ui->inputFileLineEdit->text();
	QString inFile = QFileDialog::getOpenFileName(this,
												   tr("Select input file"),
												   inputFile,
												   "Audio Files (*.wav *.aif *.ogg);;All files (*.*)");
	if (!inFile.isEmpty()) {
		ui->inputFileLineEdit->setText(inFile);
	}
}
