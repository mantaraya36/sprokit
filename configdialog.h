#ifndef CONFIGDIALOG_H
#define CONFIGDIALOG_H

#include <QDialog>

class FrequencyPlot;

namespace Ui {
class ConfigDialog;
}

class ConfigDialog : public QDialog
{
	Q_OBJECT
	
public:
	explicit ConfigDialog(QWidget *parent = 0);
	~ConfigDialog();
	
private:
	Ui::ConfigDialog *ui;
	FrequencyPlot *m_amFreqPlot;
	FrequencyPlot *m_fmFreqPlot;
};

#endif // CONFIGDIALOG_H
