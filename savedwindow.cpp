#include "savedwindow.h"
#include "ui_savedwindow.h"
#include "savedwidget.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

SavedWindow::SavedWindow(QString json_saved_path, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SavedWindow)
{
    ui->setupUi(this);
    json_path = json_saved_path;
    load_widgets();
}

SavedWindow::~SavedWindow()
{
    delete ui;
}

QString style_based_on_pora(QString pora)
{
    if(pora == "lato")
    {
        return "color: rgb(98, 11, 84); font: 700 10pt \"Ubuntu\"; background-color: rgb(236, 169, 68);";
    }
    else if(pora == "wiosna")
    {
        return "color: rgb(98, 11, 84); font: 700 10pt \"Ubuntu\"; background-color: rgb(82, 169, 74);";
    }
    else if (pora == "jesien")
    {
        return "color: rgb(98, 11, 84); font: 700 10pt \"Ubuntu\"; background-color: rgb(208, 79, 35);";
    }
    else
    {
        return "color: rgb(98, 11, 84); font: 700 10pt \"Ubuntu\"; background-color: rgb(101, 137, 192);";
    }
}

void SavedWindow::load_widgets()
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
            int row =0;
            int col =0;
            int max_col =3;

            for (auto [key, value] : json_obj.asKeyValueRange()) {
                SavedWidget *widget = new SavedWidget(json_path, this);
                widget->change_title(key.toString());
                QJsonObject title_details = value.toObject();
                QString pora_roku = title_details["pora_roku"].toString();
                QString style = style_based_on_pora(pora_roku);
                widget->change_style_sheet(style);

                QString outfit_pic = title_details["outfit_image"].toString();
                widget->change_outfit_pic(outfit_pic);

                const QJsonArray names_array = title_details["names"].toArray();
                QString str = "";
                for(const QJsonValue &val : names_array)
                {
                    str+=val.toString();
                    str+= "; ";
                }
                widget->change_dsc(str);
                qDebug() << key.toString() << " " << str << '\n';

                //now all we need to do is put those widgets into the gird
                ui->gridLayout_2->addWidget(widget, row, col);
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