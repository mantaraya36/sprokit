#include "presetswidget.h"
#include "ui_presetswidget.h"

#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QDebug>

#include "mainwindow.h"

PresetsWidget::PresetsWidget(QWidget *parent, QString title) :
    QWidget(parent),
    ui(new Ui::PresetsWidget)
{
	ui->setupUi(this);
	connect(ui->loadButton, SIGNAL(clicked()), this, SLOT(loadPreset()));
	connect(ui->saveButton, SIGNAL(clicked()), this, SLOT(savePreset()));
	connect(ui->newButton, SIGNAL(clicked()), this, SLOT(newPreset()));
	connect(ui->storeButton, SIGNAL(clicked()), this, SLOT(storePreset()));
	connect(ui->recallButton, SIGNAL(clicked()), this, SLOT(recallPreset()));
	connect(ui->removeButton, SIGNAL(clicked()), this, SLOT(removePreset()));

	this->setWindowTitle(title);
	ui->titleLabel->setText(title);
}

PresetsWidget::~PresetsWidget()
{
	delete ui;
}

void PresetsWidget::createPreset(QString name, QString contents)
{
	QListWidgetItem *newItem = new QListWidgetItem(name,ui->listWidget);
	newItem->setData(Qt::UserRole, QVariant(contents.split("||")));
	ui->listWidget->addItem(newItem);
}

QStringList PresetsWidget::getPresets()
{
	QStringList presets;
	int count = ui->listWidget->count();
	for (int i = 0; i < count; i++) {
		QListWidgetItem *item = ui->listWidget->item(i);
		presets << item->text();
		presets << item->data(Qt::UserRole).toStringList().join("||");
	}
	return presets;
}

void PresetsWidget::storePreset()
{
	QListWidgetItem *item = ui->listWidget->currentItem();
	if (item) {
		emit(requestStorePreset(item));
	}
}

void PresetsWidget::recallPreset()
{
	QListWidgetItem *item = ui->listWidget->currentItem();
	if (item) {
		QStringList contents = item->data(Qt::UserRole).toStringList();
		emit(setPresetContents(contents));
	} else {
		qDebug() << "PresetsWidget::recallPreset no item selected";
	}
}

void PresetsWidget::newPreset()
{
	QString name = QInputDialog::getText(this, tr("New Preset"), tr("Enter new preset name"));
	if (!name.isEmpty()) {
		if (!ui->listWidget->findItems(name, Qt::MatchExactly).isEmpty()) {
			QMessageBox::critical(this, tr("Error"), tr("Preset name already exists! Not created.") );
		} else {
			QListWidgetItem *newItem = new QListWidgetItem(name,ui->listWidget);
			ui->listWidget->addItem(newItem);
			ui->listWidget->setCurrentItem(newItem);
			storePreset();
		}
	}
}

void PresetsWidget::removePreset()
{
	QMessageBox::StandardButtons button =
			QMessageBox::question(this,tr("Remove preset"),
								  tr("Are you sure you want to remove the selected preset?"),
								  QMessageBox::Cancel | QMessageBox::Ok, QMessageBox::Ok);
	if (button == QMessageBox::Ok) {
		QListWidgetItem *item = ui->listWidget->takeItem(ui->listWidget->currentRow());
		if (item) {
			delete item;
		}
	}
}

void PresetsWidget::savePreset()
{
	if (ui->listWidget->selectedItems().count() == 0) {
		QMessageBox::critical(this, tr("Error"), tr("Please select a preset to save."));
		return;
	}
	QString fileName = QFileDialog::getSaveFileName(this, tr("Save Preset"));
	if (fileName.isEmpty()) {
		return;
	}
	QFile f(fileName);
	if (f.open(QIODevice::WriteOnly)) {
		f.write(QString("PRESET:" + this->windowTitle() + "\n").toLocal8Bit());
		QListWidgetItem *item = ui->listWidget->currentItem();
		QByteArray data;
		data.append(item->text());
		data.append("\n");
		data.append(item->data(Qt::UserRole).toStringList().join("||").toLocal8Bit());
		data.append("\n");
		f.write(data);
		f.close();
	} else {
		QMessageBox::critical(this, tr("Error"), tr("Could not save file."));
	}
}

void PresetsWidget::loadPreset()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Save Preset"));
	if (fileName.isEmpty()) {
		return;
	}
	QFile f(fileName);
	if (f.open(QIODevice::ReadOnly)) {
		QString fileData(f.readAll());
		f.close();
		QStringList lines = fileData.split("\n");
		if (lines.isEmpty() || lines.takeFirst() != "PRESET:" + this->windowTitle()) {
			QMessageBox::critical(this, tr("Error"), tr("Wrong preset format."));
			return;
		}
		if (lines.size() == 3) {
			QListWidgetItem *newItem = new QListWidgetItem(lines.at(0),ui->listWidget);
			newItem->setData(Qt::UserRole, QVariant(lines.at(1).split("||")));
			ui->listWidget->addItem(newItem);
		} else {
			QMessageBox::critical(this, tr("Error"), tr("Format not recognized."));
		}
	} else {
		QMessageBox::critical(this, tr("Error"), tr("Could not load file."));
	}
}
