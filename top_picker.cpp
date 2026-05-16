#include "top_picker.h"
#include "ui_top_picker.h"
#include "myownwidget.h"
#include <QJsonParseError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtGui/QImage> //used while coping the image to change size in RAM once and not every time i load the app

//13 sekund -> 10 ubran
//jka to porawic:
//1) 17 sekund -> po dodatnia update:(
//2)

//QUESTIONS TO CHECK OUT:
//How does QFile works?

//MAYBE USEFUL:
//QIODevice emits readyRead() when new data is available for reading
//QJsonObject::iterator

//Kinda forgot what i did and i need a refresh:

//TO DO:
//ADD DESC!!!
Top_picker::Top_picker(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Top_picker) //lisat inicjalizacyjan
{
    ui->setupUi(this);
    upload = new UploadWindow(this);
    upload->setModal(true);

    app_path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation); //get path where the OS will let me write data into
    QDir dir_app(app_path); //turn stirng Qstring into QDir (why couldnt i just keep Qdir from the get go? -> bc QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) return a string and i want to sue Qt dir)
    if(!dir_app.exists())
    {
        qDebug() << "made app folder";
        dir_app.mkpath("."); //create path if its not there? what is this for? shouldnt QStandardPaths::writableLocation(QStandardPaths::AppDataLocation); alwaywas return sth? -> Not always it can return just a location, but it wont make a folder for u
    }

    json_path = dir_app.filePath("tops.json");
    qDebug() << "path to json: " << json_path;

    QFile file_json (json_path);
    if(!file_json.exists())
    {
        if(file_json.open(QIODevice::WriteOnly)) { //QFile to prawnuk QIODevice
            file_json.write("{}"); // zeby nie wywalilo bledu ze json pusty
            file_json.close();
        }
        qDebug() << "made json file";
    }

    //load_from_json(file_json);
    //HERE I WILL WRITE NEW CODE WHERE I WILL LOAD SHIT FROM FILE JSON

    image_folder_path = dir_app.filePath("tops_images");
    QDir dir_image(image_folder_path);
    if(!dir_image.exists())
    {
        qDebug() << "made image folder";
       dir_image.mkpath(".");
    }
    load_widgets();
}

Top_picker::~Top_picker()
{
    delete ui;
    delete upload;
}

void Top_picker::load_widgets()
{

    qDebug() << "started to load";
    this->setUpdatesEnabled(false);
    //mamy path do jsona w QString json_path;
    //PLAN
    //Qstring ->  Qfile -> QJsonDocument -> QJsonObject -> iterate (get the name and the path to image)  -> i want to use MyOwnWidget class and use its functions to put the image and name on the widget. -> now how do I put the widgnets to the top picker UI in the grind space i made?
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
                MyOwnWidget *widget = new MyOwnWidget(this);
                connect(widget, &MyOwnWidget::selected, this, &Top_picker::handleSelection);
                widget->change_image(value.toString());
                widget->change_name(key.toString());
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
    this->setUpdatesEnabled(true);

}

void Top_picker::handleSelection(QString style, QString name)
{
    emit widgetTopSelected(style, name);
}

void Top_picker::on_adding_top_clicked()
{

    if(upload->exec() == QDialog::Accepted) //QDialog is a class with a Enum segment where Accepted = 1 and Rejected = 0; function exec() return 1 when we clicked the green check mark and 0 when we clicked the red X
    {
        QString name = upload->get_cloth_name();
        QString image_path = upload->get_path_name();
        if(name != "" && image_path !="")
        {
            //now copy the file from path to image_folder_path
            QFile plik_zrodlowy(image_path);
            QFileInfo info(plik_zrodlowy);
            QString filename = info.fileName();
            QString destination = image_folder_path +"/"+filename;
            //QFile::copy(image_path, destination);
            //so now we wan to change the image??
            QImage image;
            image.load(image_path);
            QImage image_correct_size = image.scaled(200, 200, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
            image_correct_size.save(destination);



            //now lets make a new json
            QFile file_json(json_path);

            if(file_json.open(QIODevice::ReadWrite)) {
                QByteArray bytes = file_json.readAll(); //read up on this
                file_json.close();

                QJsonParseError json_error;
                QJsonDocument json_final = QJsonDocument::fromJson(bytes, &json_error);
                //this is just for debugging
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
            //load from json (add new widgets and stuff) again - i will make a funciton that does this
        }
    }
    //copy the image from given path to the \images\tops - where should i make this folder?; im thinking about keeping the paths in json, bc i dont want the clothes to dissapear after the user closes the app; but where do i make the folder
    //then with call widget and the fucntions from htat widget to add it with correct title and image

