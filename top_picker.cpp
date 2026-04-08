#include "top_picker.h"
#include "ui_top_picker.h"

Top_picker::Top_picker(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Top_picker)
{
    ui->setupUi(this);
    upload = new UploadWindow(this);
    upload->setModal(true);

    app_path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir_app(app_path);
    if(!dir_app.exists())
    {
        dir_app.mkpath(".");
    }

    json_path = dir_app.filePath("tops.json");
    QFile file_json (json_path);
    if(!file_json.exists())
    {
        if(file_json.open(QIODevice::WriteOnly)) {
            file_json.write("[]"); // zeby nie wywalilo bledu ze json pusty
            file_json.close();
        }
    }

    image_folder_path = dir_app.filePath("tops_images");
    QDir dir_image(image_folder_path);
    if(!dir_image.exists())
    {
       dir_image.mkpath(".");
    }
}

Top_picker::~Top_picker()
{
    delete ui;
    delete upload;
}

void Top_picker::on_adding_top_clicked()
{

    if(upload->exec() == QDialog::Accepted) //QDialog is a class with a Enum segment where Accepted = 1 and Rejected = 0; function exec() return 1 when we clicked the green check mark and 0 when we clicked the red X
    {
        QString name = upload->get_topname();
        QString image_path = upload->get_path_name();
        if(name != "" && image_path !="")
        {
            //now copy the file from path to image_folder_path
            QFile plik_zrodlowy(image_path);
            QFileInfo info(plik_zrodlowy);
            QString filename = info.fileName();
            QString destination = image_folder_path +"/"+filename;
            QFile::copy(image_path, destination);

            //write to json

            //load from json (add new widgets and stuff) again
        }
    }
    //copy the image from given path to the \images\tops - where should i make this folder?; im thinking about keeping the paths in json, bc i dont want the clothes to dissapear after the user closes the app; but where do i make the folder
    //then with call widget and the fucntions from htat widget to add it with correct title and image
}

