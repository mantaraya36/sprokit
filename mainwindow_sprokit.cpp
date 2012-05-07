#include "mainwindow_sprokit.h"
#include "ui_mainwindow_sprokit.h"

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
	connect(&valueHideTimer, SIGNAL(timeout()), SLOT(hideValue()));
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::valueChanged(int value)
{
	m_valueLabel->setVisible(true);
	m_valueLabel->move(QCursor::pos().x(), QCursor::pos().y() - m_valueLabel->height() - 5);
	m_valueLabel->setText(QString::number(value));
	qDebug() << "value";
	valueHideTimer.start(2000);
}

void MainWindow::hideValue()
{
	m_valueLabel->hide();
}
