#ifndef STARTUP_H
#define STARTUP_H

#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "mainwindow.h"
#include "washingwindow.h"
#include "savedwindow.h"
#include "weatherpopup.h"
#include "infoforusers.h"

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
    void on_pushButton_3_clicked();

    void change_temputure(double temp);
    void change_weather_image(int dsc);

    void have_reply();
    void check_weather();

    void on_weather_image_clicked();

    void on_pushButton_4_clicked();

private:
    Ui::StartUp *ui;
    MainWindow* main;
    washingWindow* wash;
    SavedWindow* save;
    WeatherPopUp* wearher_pop_up;

    //the files:
    QString app_path;
    QString json_washing_path;
    QString json_saved_path;

    //for API:
    QNetworkAccessManager* manager;
    QNetworkReply* reply;
    QByteArray jsonResponse;

    InfoForUsers* info;

};

#endif // STARTUP_H
