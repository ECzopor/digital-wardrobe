#include "savedexapmle.h"
#include "ui_savedexapmle.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

SavedExapmle::SavedExapmle(QString json, QString str, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SavedExapmle)
{
    ui->setupUi(this);
    title = str;
    ui->label->setText(title);
    json_path = json;
    load_images();
}

SavedExapmle::~SavedExapmle()
{
    delete ui;
}

void SavedExapmle::load_images()
{
    QFile json_file(json_path);
    if (json_file.open(QIODevice::ReadWrite))
    {
        QByteArray json_binary = json_file.readAll();
        json_file.close();

        QJsonDocument json_final = QJsonDocument::fromJson(json_binary);

        if(json_final.isObject())
        {
            QJsonObject json_obj = json_final.object();

            QJsonObject title_details = json_obj[title].toObject();
            const QJsonArray images_array = title_details["images"].toArray();

            int count_top =1;
            int count_item =1;
            int count_pants =1;
            for(const QJsonValue &val : images_array)
            {
                QString style = val.toString();

                if(style.contains("tops_images"))
                {
                    QString look_up = "top_" + QString::number(count_top); //to_string nie działa
                    QPushButton *dynamic_button = this->findChild<QPushButton*>(look_up);
                    if(dynamic_button)
                    {
                        dynamic_button->setStyleSheet(style);
                    }
                    count_top++;
                }
                else if(style.contains("pants_images"))
                {
                    QString look_up = "pants_" + QString::number(count_pants); //to_string nie działa
                    QPushButton *dynamic_button = this->findChild<QPushButton*>(look_up);
                    if(dynamic_button)
                    {
                        dynamic_button->setStyleSheet(style);
                    }
                    count_pants++;
                }
                else if(style.contains("items_images"))
                {
                    QString look_up = "item_" + QString::number(count_item); //to_string nie działa
                    QPushButton *dynamic_button = this->findChild<QPushButton*>(look_up);
                    if(dynamic_button)
                    {
                        dynamic_button->setStyleSheet(style);
                    }
                    count_item++;
                }
            }

        }
    }
}