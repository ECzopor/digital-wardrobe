#include "startup.h"
#include "ui_startup.h"
#include <QSettings> //for the API
#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

StartUp::StartUp(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::StartUp)
{
    ui->setupUi(this);
    main = nullptr;
    wash = nullptr;


    //tu przypisujemy app_path

    this->app_path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation); //get path where the OS will let me write data into
    QDir dir_app(app_path); //turn stirng Qstring into QDir (why couldnt i just keep Qdir from the get go? -> bc QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) return a string and i want to sue Qt dir)
    if(!dir_app.exists())
    {
        qDebug() << "made app folder";
        dir_app.mkpath("."); //create path if its not there? what is this for? shouldnt QStandardPaths::writableLocation(QStandardPaths::AppDataLocation); alwaywas return sth? -> Not always it can return just a location, but it wont make a folder for u
    }

    //tu przypisujemy json_washing_path
    json_washing_path = dir_app.filePath("washing.json");

    QFile file_json (json_washing_path);
    if(!file_json.exists())
    {
        if(file_json.open(QIODevice::WriteOnly)) { //QFile to prawnuk QIODevice
            file_json.write("{}"); // zeby nie wywalilo bledu ze json pusty
            file_json.close();
        }
    }

    //tu przypisujemy json_saved_path
    json_saved_path = dir_app.filePath("saved.json");

    QFile file_json_saved (json_saved_path);
    if(!file_json_saved.exists())
    {
        if(file_json_saved.open(QIODevice::WriteOnly)) { //QFile to prawnuk QIODevice
            file_json_saved.write("{}"); // zeby nie wywalilo bledu ze json pusty
            file_json_saved.close();
        }
    }
    qDebug() << "WE ARE CHECKING WEATHER";
    check_weather();
    this->showMaximized();
}


StartUp::~StartUp()
{
    if(main)
    {
        delete main;
    }
    delete ui;
    delete wash;
    delete save;
    delete manager;
    delete wearher_pop_up;
    delete info;
}

void StartUp::on_pushButton_clicked()
{
    main = new MainWindow(app_path, json_washing_path, json_saved_path);
    main->showMaximized();
}


void StartUp::on_pushButton_2_clicked()
{
    wash = new washingWindow(json_washing_path);
    wash->show();
}


void StartUp::on_pushButton_3_clicked()
{
    save = new SavedWindow(json_saved_path);
    save->show();
}

void StartUp::change_temputure(double temp)
{
    QString str = QString::number(temp, 'f', 1) + "°C";
    ui->label->setText(str);
}

void StartUp::change_weather_image(int dsc)
{
    qDebug() << "HEREEEEEEE" << dsc;
    if(200 <= dsc && dsc <300)
    {
        //BURZA X
        ui->weather_image->setStyleSheet("image: url(:/images/thunder-blob.png);");
    }
    else if(300 <= dsc && dsc <600)
    {
        //DESZCZ X
        ui->weather_image->setStyleSheet("image: url(:/images/rain-blob.png);");
    }
    else if(600 <= dsc && dsc <700)
    {
        //ŚNIEG X
        ui->weather_image->setStyleSheet("image: url(:/images/snow-blob.png);");
    }
    else if(700 <= dsc && dsc <800)
    {
        //ATMOSFERA
        ui->weather_image->setStyleSheet("image: url(:/images/fog-blob.png);");
    }
    else if(dsc == 800)
    {
        //BEZCHMURNE NIEBO X
        ui->weather_image->setStyleSheet("image: url(:/images/sun-blob.png);");
    }
    else
    {
        qDebug() << "we are in the chmury";
        //CHMURY X
        ui->weather_image->setStyleSheet("image: url(:/images/cloud-blob.png);");
    }

}

void StartUp::have_reply()
{
    qDebug() << "WE HAVE A REPLY !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!";
    if (reply->error() == QNetworkReply::NoError) {
        jsonResponse = reply->readAll();
        //qDebug() << "Dane:" << jsonResponse;
        //now lets change the tmep and the image
        QJsonDocument json_doc = QJsonDocument::fromJson(jsonResponse);
        QJsonObject json_obj = json_doc.object();
        QJsonArray json_big_boy = json_obj["list"].toArray();
        QJsonObject json_first_log = json_big_boy[0].toObject();

        double temp = json_first_log["main"].toObject()["temp"].toDouble();
        this->change_temputure(temp);

        int weatherDescription = json_first_log["weather"].toArray()[0].toObject()["id"].toInt();
        this->change_weather_image(weatherDescription);
    }
    else
    {
        qDebug() << "oh no:[";
    }

    reply->deleteLater();
    reply = nullptr;
}

void StartUp::check_weather()
{
    qDebug() << "WE ARE CHECKING WEATHER !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!";
    QString path_to_ini = QCoreApplication::applicationDirPath() + "/config.ini";
    QSettings settings(path_to_ini, QSettings::IniFormat);

    QString api_key = settings.value("API/WeatherKey").toString();
    QString zpi_code = settings.value("CITY/ZipCode").toString();
    QString country_code = settings.value("CITY/CountryCode").toString();

    QString url = QString("https://api.openweathermap.org/data/2.5/forecast?zip=%1,%2&appid=%3&units=metric").arg(zpi_code).arg(country_code).arg(api_key);

    manager = new QNetworkAccessManager(this);
    //tu zrobie connect (tak robi QT documantation)
    connect(manager, &QNetworkAccessManager::finished, this, &StartUp::have_reply);
    reply = manager->get(QNetworkRequest(QUrl(url)));
    qDebug() << "AT THE EMD OF CHECKING WEATHER !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!";
}


void StartUp::on_weather_image_clicked()
{
    qDebug() <<"you clicked the button";
    wearher_pop_up = new WeatherPopUp(jsonResponse, this);
    qDebug() <<"are we here??";

    wearher_pop_up->show();
}


void StartUp::on_pushButton_4_clicked()
{
    info = new InfoForUsers(this);
    info->show();
}

