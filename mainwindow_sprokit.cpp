#include "mainwindow_sprokit.h"
#include "ui_mainwindow_sprokit.h"
#include "configdialog.h"

#include <QMouseEvent>
#include <QDebug>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	m_valueLabel = new QLabel("hello");
	m_valueLabel->setWindowFlags(Qt::ToolTip);
	setMouseTracking (true);
	connect(ui->gainDial,SIGNAL(valueChanged(int)), SLOT(valueChanged(int)));
	connect(ui->preDelayDial,SIGNAL(valueChanged(int)), SLOT(valueChanged(int)));
	connect(ui->spreadDial,SIGNAL(valueChanged(int)), SLOT(valueChanged(int)));

	connect(ui->level1Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level2Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level3Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level4Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level5Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level6Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level7Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));
	connect(ui->level8Slider, SIGNAL(valueChanged(int)), SLOT(levelChange(int)));

	connect(ui->mix1Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix2Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix3Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix4Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix5Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix6Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix7Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));
	connect(ui->mix8Slider, SIGNAL(valueChanged(int)), SLOT(mixChange(int)));

	connect(&valueHideTimer, SIGNAL(timeout()), SLOT(hideValue()));
	connect(ui->actionConfiguration,SIGNAL(triggered()),SLOT(openConfiguration()));
	connect(ui->actionQuit,SIGNAL(triggered()),SLOT(close()));
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::openConfiguration()
{
	ConfigDialog dialog;
	dialog.exec();
}

void MainWindow::valueChanged(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number(value));
	valueHideTimer.start(1000);
}

void MainWindow::levelChange(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number((18.0 * value/100.0) - 12.0) + "dB");
	valueHideTimer.start(1000);
}

void MainWindow::mixChange(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number(value) + "%");
	valueHideTimer.start(1000);
}

void MainWindow::hideValue()
{
	m_valueLabel->hide();
}
