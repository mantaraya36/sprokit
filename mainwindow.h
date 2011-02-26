#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

namespace Ui {
    class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();

  public slots:
    void process();

protected:
    void changeEvent(QEvent *e);

private:
    Ui::MainWindow *ui;

    void readSettings();
    void writeSettings();

  private slots:
    void browseInput();
    void browseOutput();
};

#endif // MAINWINDOW_H
