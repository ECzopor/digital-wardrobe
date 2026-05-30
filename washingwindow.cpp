#include "washingwindow.h"
#include "ui_washingwindow.h"
#include "washwidget.h"
#include <QJsonParseError>
#include <QJsonDocument>
#include <QJsonObject>

washingWindow::washingWindow(QString json, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::washingWindow)
{
    ui->setupUi(this);
    this->json_path = json;
    load_widgets();
}

washingWindow::~washingWindow()
{
    delete ui;
    //you need to delete all the widgets (i mean you dont need to bc of QT but it would be nice:
}

void washingWindow::load_widgets()
{
    //CHNAGE TACTICS: switch so the files are generated at start up;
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
            //code inspired by: https://doc.qt.io/qt-6/qjsonobject.html#asKeyValueRange-1
            int row =0;
            int col =0;
            int max_col =3;

            for (auto [key, value] : json_obj.asKeyValueRange()) {
                qDebug() << key << "->" << value;
                washwidget *widget = new washwidget(json_path, this);
                widget->change_image(key.toString());
                //now all we need to do is put those widgets into the gird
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

}