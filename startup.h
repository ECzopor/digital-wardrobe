#ifndef STARTUP_H
#define STARTUP_H

#include <QMainWindow>
#include "mainwindow.h"
#include "washingwindow.h"

namespace Ui {
class StartUp;
}

class StartUp : public QMainWindow
{
    Q_OBJECT

public:
    explicit StartUp(QWidget *parent = nullptr);
    ~StartUp();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::StartUp *ui;
    MainWindow* main;
    washingWindow* wash;

    //the files:
    QString app_path;
    QString json_washing_path;
    QString json_saved_path;
};

#endif // STARTUP_H
