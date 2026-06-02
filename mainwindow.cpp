#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QJsonParseError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>


MainWindow::MainWindow(QString app, QString washing, QString saved, QWidget *parent)
    : QDialog(parent) //konstruktor rodzica
    , ui(new Ui::MainWindow) //tworzenie nowego obiektu z namespace Ui i przypsianei go to wskaznika ui (patrz: etykieta private z tej klasy)
{
    ui->setupUi(this); //funkcja wygenerowana przez qt wedlug tego co wyklikalam (kolorki itp) w Designerze

    // ui->top_main->setText("MAIN\nTOP"); //this works, but im not sure if it's the most "professional" way to do it
    // ui->pants_main->setText("MAIN\nPANTS");
    // ui->item_main->setText("MAIN\nITEM");

    used.clear();

    top = new Top_picker(this); //maybe do this without new actually
    connect(top, &Top_picker::widgetTopSelected, this, &MainWindow::setTop);
    //UWAGA - JEZELI BEDZIESZ LADOWAC ZDJECIA W KONSTUKTORZE TOP PICKER ZMIEN, ZEBY WSKAZNIK TOP LADOWAL SIE DOPIERO W MOMENCIE GDY KLIKNIESZ GOZIK
    top->setModal(true); //blokuje glowne okno, gdy top picker jest otwarty

    pants = new Pants_picker(this);
    connect(pants, &Pants_picker::widgetPantsSelected, this, &MainWindow::setPants);
    pants->setModal(true);

    item = new Item_picker(this);
    connect(item, &Item_picker::widgetItemSelected, this, &MainWindow::setItem);
    item->setModal(true);

    this->app_path = app;
    this->json_saved_path = saved;
    this->json_washing_path = washing;

    app_path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir_app(app_path);
    if(!dir_app.exists())
    {
        qDebug() << "made app folder";
        dir_app.mkpath(".");
    }

    outfits_image_folder_path = dir_app.filePath("outfits_images");
    QDir dir_image(outfits_image_folder_path);
    if(!dir_image.exists())
    {
        qDebug() << "made outfits_images folder";
        dir_image.mkpath(".");
    }

    this->showMaximized();
    ui->gridLayout->setAlignment(Qt::AlignCenter);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete top; //funfact: QT should handle this for me, bc it prevents memory leaks with its parent-child (QMainWindow) policy:] ALE NIE ZASZKODZI
    delete pants;
}

void MainWindow::set_button (QPushButton*	x)
{
    this->button = x;
}

QPushButton* MainWindow::get_button() const
{
    return this->button;
}

void MainWindow::setTop(QString style, QString name)
{
    //WAIT ISN'T
    get_button()->setStyleSheet(style);
    get_button()->setText("");
    used.push_back(std::make_pair(style, name));
    top->close();
}

void MainWindow::setPants(QString style, QString name)
{
    get_button()->setStyleSheet(style);
    get_button()->setText("");
    used.push_back(std::make_pair(style, name));
    pants->close();
}

void MainWindow::setItem(QString style, QString name)
{
    get_button()->setStyleSheet(style);
    get_button()->setText("");
    used.push_back(std::make_pair(style, name));
    for(int i =0; i < used.size(); i++)
    {
        qDebug() << used[i] << '\n';
    }
    item->close();
}

void MainWindow::on_top_main_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    top->show();
}
void MainWindow::on_top_2_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    top->show();
}
void MainWindow::on_top_3_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    top->show();
}


void MainWindow::on_pants_main_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    pants->show();
}
void MainWindow::on_pants_2_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    pants->show();
}
void MainWindow::on_pants_3_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    pants->show();
}


void MainWindow::on_item_main_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    item->show();
}
void MainWindow::on_item_2_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    item->show();
}
void MainWindow::on_item_3_clicked()
{
    set_button(qobject_cast<QPushButton*>(sender()));
    item->show();
}


void MainWindow::on_washButton_clicked()
{
    //przy klikaniu trzeba bedzie zapisac vector used do tego jsona:
    for(auto i = used.begin(); i != used.end(); i++)
    {
        QString style = i->first;
        QString name = i->second;

        QFile file_json(json_washing_path);

        if(file_json.open(QIODevice::ReadWrite)) {
            QByteArray bytes = file_json.readAll();//we want to get the file to RAM
            file_json.close();

            QJsonParseError json_error;
            QJsonDocument json_final = QJsonDocument::fromJson(bytes, &json_error); //uruchamia paerser ktory umie interpretowac JSON
            //this is just for debugging:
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
                json_object[style] = name; // mozesz tez uzyczc insert
                json_final.setObject(json_object); //so are we updating the json final now (RAM)
                if(file_json.open(QIODevice::WriteOnly))
                    file_json.write(json_final.toJson()); // so we are again updating the file (DYSK)
                file_json.close();
            }
        }
        else
        {
            qDebug() << "fucked sth up with object json (its not an object?)";
        }
    }

    ui->washButton->setStyleSheet("background-color: rgb(151, 72, 87);");
}


void MainWindow::on_saveButton_clicked()
{
    saved_info = new SavedInfo();
    saved_info->setModal(true);
    saved_info->show();

    std::vector<QString> help;
    std::vector<QString> help2;
    QString title, pora_roku;
    QString style;

    if(saved_info->exec() == QDialog::Accepted)
    {
        title = saved_info->get_title();
        pora_roku = saved_info->get_pora_roku();
        QString image_path = saved_info->get_path_name();

        if(title == "" || image_path == "")
        {
            return;
        }

        QFile plik_zrodlowy(image_path);
        QFileInfo info(plik_zrodlowy);
        QString filename = info.fileName();
        QString destination = outfits_image_folder_path +"/"+filename;
        QImage image;
        image.load(image_path);
        QImage image_correct_size = image.scaled(200, 200, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        image_correct_size.save(destination);

        style = "border-image: url(" + destination + ");";



        for(auto i =0; i < used.size(); i++)
        {
            help2.push_back(used[i].second);
            help.push_back(used[i].first);
        }
    }

    QFile json_file(json_saved_path);

    if(json_file.open(QIODevice::ReadWrite)) {
        QByteArray bytes = json_file.readAll();
        json_file.close();

        QJsonDocument json_final = QJsonDocument::fromJson(bytes);
        if(json_final.isObject())
        {
            QJsonObject json_object = json_final.object();
            ///
            QJsonArray json_help;
            for(const auto&item : help)
            {
                json_help.append(item);
            }
            QJsonArray json_help2;
            for(const auto&item : help2)
            {
                json_help2.append(item);
            }
            QJsonObject title_details;
            title_details["pora_roku"] = pora_roku;
            title_details["outfit_image"] =style;
            title_details["images"] = json_help;
            title_details["names"] = json_help2;
            ///
            json_object[title] = title_details;
            json_final.setObject(json_object);


            if(json_file.open(QIODevice::WriteOnly))
                json_file.write(json_final.toJson());
            json_file.close();
        }
    }

    ui->saveButton->setStyleSheet("background-color: rgb(151, 72, 87);");
}

