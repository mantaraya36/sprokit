#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

namespace Ui {
    class MainWindow;
}

class RtSynth;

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
    RtSynth *m_rtsynth;

    void readSettings();
    void writeSettings();

  private slots:
    void browseInput();
    void browseOutput();
    void runRt(bool run);
};

#endif // MAINWINDOW_H
