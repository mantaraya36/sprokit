#include "sprokitpresets.h"
#include "ui_sprokitpresets.h"

#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QDebug>

#include "mainwindow.h"
#include "sprokitparameters.h"

SprokitPresetsWidget::SprokitPresetsWidget(QWidget *parent, QVector<QByteArray> *presets) :
    QWidget(parent),
	ui(new Ui::SprokitPresetsWidget)
{
	ui->setupUi(this);
//	connect(ui->loadButton, SIGNAL(clicked()), this, SLOT(loadPreset()));
//	connect(ui->saveButton, SIGNAL(clicked()), this, SLOT(savePreset()));
	connect(ui->newButton, SIGNAL(clicked()), this, SLOT(newPreset()));
	connect(ui->recallButton, SIGNAL(clicked()), this, SLOT(recallPreset()));
	connect(ui->removeButton, SIGNAL(clicked()), this, SLOT(removePreset()));

	m_presets = presets;
	foreach(QByteArray presetData, *m_presets) {
		SprokitParameters params;
		QDataStream st(presetData);
		st >> params;
		createPresetItem(params.presetName, presetData);
	}
}

SprokitPresetsWidget::~SprokitPresetsWidget()
{
	delete ui;
}

void SprokitPresetsWidget::createPresetItem(QString name, QByteArray data)
{
	QListWidgetItem *newItem = new QListWidgetItem(name,ui->listWidget);
	newItem->setData(Qt::UserRole, data);
	ui->listWidget->addItem(newItem);
}

void SprokitPresetsWidget::setCurrentData(QByteArray &data)
{
	m_curData = data;
}

void SprokitPresetsWidget::recallPreset()
{
	QListWidgetItem *item = ui->listWidget->currentItem();
	if (item) {
		close();
		emit applyPreset(item->data(Qt::UserRole).toByteArray());
		close();
	} else {
		qDebug() << "PresetsWidget::recallPreset no item selected";
	}
}

void SprokitPresetsWidget::newPreset()
{
	QString name = QInputDialog::getText(this, tr("New Preset"), tr("Enter new preset name"));
	if (!name.isEmpty()) {
		if (!ui->listWidget->findItems(name, Qt::MatchExactly).isEmpty()) {
			QMessageBox::critical(this, tr("Error"), tr("Preset name already exists! Not created.") );
		} else {
			SprokitParameters params;
			QDataStream st(&m_curData, QIODevice::ReadOnly);
			st >> params;
			params.presetName = name;

			QByteArray serialPreset;
			QDataStream stout(&serialPreset, QIODevice::WriteOnly);
			stout << params;
			createPresetItem(name, serialPreset);
			m_presets->append(serialPreset);
		}
	}
}

void SprokitPresetsWidget::removePreset()
{
	QMessageBox::StandardButtons button =
			QMessageBox::question(this,tr("Remove preset"),
								  tr("Are you sure you want to remove the selected preset?"),
								  QMessageBox::Cancel | QMessageBox::Ok, QMessageBox::Ok);
	if (button == QMessageBox::Ok) {
		int index = ui->listWidget->currentRow();
		QListWidgetItem *item = ui->listWidget->takeItem(index);
		if (item) {
			delete item;
			m_presets->remove(index);
		}
	}
}

//void PresetsWidget::savePreset()
//{
//	if (ui->listWidget->selectedItems().count() == 0) {
//		QMessageBox::critical(this, tr("Error"), tr("Please select a preset to save."));
//		return;
//	}
//	QString fileName = QFileDialog::getSaveFileName(this, tr("Save Preset"), QDir::homePath());
//	if (fileName.isEmpty()) {
//		return;
//	}
//	QFile f(fileName);
//	QListWidgetItem *item = ui->listWidget->currentItem();
//	QString presetText = "PRESET:" + this->windowTitle() + "\n";
//	presetText += item->text() + "\n";
//	presetText += item->data(Qt::UserRole).toStringList().join("||") + "\n";
//	qDebug() << "PresetsWidget::savePreset() " << fileName << presetText ;
//	if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
//		f.write(presetText.toLocal8Bit());
//		f.close();
//	} else {
//		QMessageBox::critical(this, tr("Error"), tr("Could not save file."));
//	}
//}

//void PresetsWidget::loadPreset()
//{
//	QString fileName = QFileDialog::getOpenFileName(this, tr("Load Preset"));
//	if (fileName.isEmpty()) {
//		return;
//	}
//	emit(requestLoadPreset(fileName));
//}
