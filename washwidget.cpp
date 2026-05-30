#include "washwidget.h"
#include "ui_washwidget.h"
#include <QFile>
#include <QJsonParseError>
#include <QJsonDocument>
#include <QJsonObject>

washwidget::washwidget(QString json, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::washwidget)
{
    ui->setupUi(this);
    this->json_washed = json;
}

washwidget::~washwidget()
{
    delete ui;
}

void washwidget::change_image(QString style)
{
    ui->pushButton->setStyleSheet(style);
}

QString washwidget::get_image()
{
    return ui->pushButton->styleSheet();
}

void washwidget::on_checkBox_checkStateChanged(const Qt::CheckState &arg1)
{
    //tu zrob  tak ze zniknie z widgets i zniknie z jsona
    QString ans = "color: rgb(6, 32, 73); background-color: rgb(58, 142, 69);";
    ui->checkBox->setStyleSheet(ans);
    QFile json_file(json_washed);
    if(json_file.open(QIODevice::ReadWrite))
    {
        QByteArray bytes = json_file.readAll(); //read up on this
        json_file.close();

        QJsonDocument json_final = QJsonDocument::fromJson(bytes);

        if(json_final.isObject())
        {
            QJsonObject json_obj = json_final.object();
            QString key = get_image();
            json_obj.remove(key);
            json_final.setObject(json_obj); //RAM

            if(json_file.open(QIODevice::WriteOnly))
                json_file.write(json_final.toJson()); //DYSK
            json_file.close();
        }
    }

}

