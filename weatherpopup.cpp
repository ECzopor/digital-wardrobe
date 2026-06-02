#include "weatherpopup.h"
#include "ui_weatherpopup.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

WeatherPopUp::WeatherPopUp(QByteArray response, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::WeatherPopUp)
{
    ui->setupUi(this);
    this->jsonResponse = response;
    fill_the_data();
}

WeatherPopUp::~WeatherPopUp()
{
    delete ui;
}

void WeatherPopUp::fill_the_data()
{
    qDebug() << "we are in the fill part";
    QJsonDocument json_doc = QJsonDocument::fromJson(jsonResponse);
    QJsonObject json_obj = json_doc.object();
    QJsonArray json_big_boy = json_obj["list"].toArray();
    QJsonObject json_first_log = json_big_boy[0].toObject();
    qDebug() << "after analizing the array";

    double temp = json_first_log["main"].toObject()["temp"].toDouble();
    QString str = QString::number(temp, 'f', 1) + "°C";
    ui->label_avg->setText(str);

    temp = json_first_log["main"].toObject()["feels_like"].toDouble();
    str = QString::number(temp, 'f', 1) + "°C";
    ui->label_feels->setText(str);

    temp = json_first_log["main"].toObject()["temp_min"].toDouble();
    str = QString::number(temp, 'f', 1) + "°C";
    ui->label_min->setText(str);

    temp = json_first_log["main"].toObject()["temp_max"].toDouble();
    str = QString::number(temp, 'f', 1) + "°C";
    ui->label_max->setText(str);

    QString weatherDescription = json_first_log["weather"].toArray()[0].toObject()["description"].toString();
    ui->label_dsc->setText(weatherDescription);

    temp = json_first_log["pop"].toDouble()*100.0;
    str = QString::number(temp, 'f', 1) + "%";
    ui->label_chance->setText(str);

    if(json_first_log.contains("rain"))
    {
        temp = json_first_log["rain"].toObject()["3h"].toDouble();
        str = QString::number(temp) + "mm";
        ui->label_vol->setText(str);
    }
    else
    {
        ui->label_vol->setText("0mm");

    }

}