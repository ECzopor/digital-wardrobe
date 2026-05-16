#include "pants_picker.h"
#include "ui_pants_picker.h"
#include "myownwidget.h"
#include <QJsonParseError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtGui/QImage>


Pants_picker::Pants_picker(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Pants_picker)
{
    ui->setupUi(this);
    upload = new UploadWindow(this);
    upload->setModal(true);

    app_path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir_app(app_path);
    if(!dir_app.exists())
    {
        qDebug() << "made app folder";
        dir_app.mkpath(".");
    }

    json_path = dir_app.filePath("pants.json");
    qDebug() << "path to json: " << json_path;

    QFile file_json (json_path);
    if(!file_json.exists())
    {
        if(file_json.open(QIODevice::WriteOnly)) {
            file_json.write("{}");
            file_json.close();
        }
        qDebug() << "made json file";
    }


    image_folder_path = dir_app.filePath("pants_images");
    QDir dir_image(image_folder_path);
    if(!dir_image.exists())
    {
        qDebug() << "made image folder";
        dir_image.mkpath(".");
    }
    load_widgets();
}

Pants_picker::~Pants_picker()
{
    delete ui;
    delete upload;
}

void Pants_picker::load_widgets()
{

    qDebug() << "started to load";
    this->setUpdatesEnabled(false);
    QFile json_file(json_path);
    if (json_file.open(QIODevice::ReadWrite))
    {
        QByteArray json_binary = json_file.readAll();
        json_file.close();

        QJsonParseError json_error;
        QJsonDocument json_final = QJsonDocument::fromJson(json_binary, &json_error);
        if(json_error.error != QJsonParseError::NoError)
        {
            qDebug() << "Er in json parsing - load widget" << json_error.errorString();
            return;
        }
        else
        {
            qDebug() << "loading WORKS";
        }

        if(json_final.isObject())
        {
            QJsonObject json_obj = json_final.object();
            int row =0;
            int col =0;
            int max_col =3;

            for (auto [key, value] : json_obj.asKeyValueRange()) {
                qDebug() << key << "->" << value;
                MyOwnWidget *widget = new MyOwnWidget(this);
                connect(widget, &MyOwnWidget::selected, this, &Pants_picker::handleSelection);
                widget->change_image(value.toString());
                widget->change_name(key.toString());
                ui->gridLayout_3->addWidget(widget, row, col);
                col++;
                if(col >= max_col)
                {
                    col=0;
                    row++;
                }

            }
        }
    }
    this->setUpdatesEnabled(true);

}

void Pants_picker::handleSelection(QString style, QString name)
{
    emit widgetPantsSelected(style, name); //catch this
}

void Pants_picker::on_adding_pants_clicked()
{
    if(upload->exec() == QDialog::Accepted)
    {
        QString name = upload->get_cloth_name();
        QString image_path = upload->get_path_name();
        if(name != "" && image_path !="")
        {
            QFile plik_zrodlowy(image_path);
            QFileInfo info(plik_zrodlowy);
            QString filename = info.fileName();
            QString destination = image_folder_path +"/"+filename;
            QImage image;
            image.load(image_path);
            QImage image_correct_size = image.scaled(200, 200, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
            image_correct_size.save(destination);


            QFile file_json(json_path);

            if(file_json.open(QIODevice::ReadWrite)) {
                QByteArray bytes = file_json.readAll();
                file_json.close();

                QJsonParseError json_error;
                QJsonDocument json_final = QJsonDocument::fromJson(bytes, &json_error);
                if(json_error.error != QJsonParseError::NoError)
                {
                    qDebug() << "Er in json parsing" << json_error.errorString();
                    return;
                }
                else
                {
                    qDebug() << "getting the pic WORKS^^";
                }

                if(json_final.isObject())
                {
                    QJsonObject json_object = json_final.object();
                    json_object[name] =destination; // mozesz tez uzyczc insert
                    json_final.setObject(json_object);

                    if(file_json.open(QIODevice::WriteOnly))
                        file_json.write(json_final.toJson()); // zeby nie wywalilo bledu ze json pusty
                    file_json.close();
                }
            }
            else
            {
                qDebug() << "fucked sth up with object json (its not an object?)";
            }
        }
        load_widgets();
    }
}

