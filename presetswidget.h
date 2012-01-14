#ifndef PRESETSWIDGET_H
#define PRESETSWIDGET_H

#include <QWidget>
#include <QHash>

class QListWidgetItem;

namespace Ui {
class PresetsWidget;
}

class PresetsWidget : public QWidget
{
	Q_OBJECT

public:
	explicit PresetsWidget(QWidget *parent = 0, QString title = QString());
	~PresetsWidget();

	void createPreset(QString name, QString contents);
	QStringList getPresets();

public Q_SLOTS:
	void storePreset();
	void recallPreset();
	void newPreset();
	void removePreset();
	void savePreset();
	void loadPreset();

signals:
	void requestStorePreset(QListWidgetItem *item);
	void setPresetContents(QStringList contents);
	void requestLoadPreset(QString fileName);

private:
	Ui::PresetsWidget *ui;
};

#endif // PRESETSWIDGET_H
