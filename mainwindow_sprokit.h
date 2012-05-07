#ifndef MAINWINDOW_SPROKIT_H
#define MAINWINDOW_SPROKIT_H

#include <QMainWindow>
#include <QTimer>

class QLabel;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
	Q_OBJECT
	
public:
	explicit MainWindow(QWidget *parent = 0);
	~MainWindow();


private:
	QLabel *m_valueLabel;
	Ui::MainWindow *ui;
	QTimer valueHideTimer;

private Q_SLOTS:
	void valueChanged(int value);
	void hideValue();
};

#endif // MAINWINDOW_SPROKIT_H
