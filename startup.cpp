#include "startup.h"
#include "ui_startup.h"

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

