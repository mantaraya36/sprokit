#ifndef PROCESSDIALOG_H
#define PROCESSDIALOG_H

#include <QDialog>

namespace Ui {
class ProcessDialog;
}

class ProcessDialog : public QDialog
{
	Q_OBJECT
	
public:
	explicit ProcessDialog(QWidget *parent = 0,
						   QString inputFile = QString(),
						   bool singleFile = true);
	~ProcessDialog();

	QString inputFilename();
	bool singleFile();
	
private:
	Ui::ProcessDialog *ui;

private Q_SLOTS:
	void browseFile();
};

#endif // PROCESSDIALOG_H
