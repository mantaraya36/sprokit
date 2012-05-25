#ifndef SPROKITPRESETSWIDGET_H
#define SPROKITPRESETSWIDGET_H

#include <QWidget>
#include <QHash>

class QListWidgetItem;

namespace Ui {
class SprokitPresetsWidget;
}

class SprokitPresetsWidget : public QWidget
{
	Q_OBJECT

public:
	explicit SprokitPresetsWidget(QWidget *parent, QVector<QByteArray> *presets);
	~SprokitPresetsWidget();

	void createPresetItem(QString name, QByteArray data);
	void setCurrentData(QByteArray & data);

public Q_SLOTS:
	void recallPreset();
	void newPreset();
	void removePreset();

signals:
	void applyPreset(QByteArray data);

private:
	Ui::SprokitPresetsWidget *ui;
	QVector<QByteArray> *m_presets;
	QByteArray m_curData;
};

#endif // SPROKITPRESETSWIDGET_H
