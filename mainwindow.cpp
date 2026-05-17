#include "mainwindow.h"
#include "./ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QDialog(parent) //konstruktor rodzica
    , ui(new Ui::MainWindow) //tworzenie nowego obiektu z namespace Ui i przypsianei go to wskaznika ui (patrz: etykieta private z tej klasy)
{
    ui->setupUi(this); //funkcja wygenerowana przez qt wedlug tego co wyklikalam (kolorki itp) w Designerze

    ui->top_main->setText("MAIN\nTOP"); //this works, but im not sure if it's the most "professional" way to do it
    ui->pants_main->setText("MAIN\nPANTS");
    ui->item_main->setText("MAIN\nITEM");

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

    //teraz tu bedzie JSON WASHING MACHINE:
    app_path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation); //get path where the OS will let me write data into
    QDir dir_app(app_path); //turn stirng Qstring into QDir (why couldnt i just keep Qdir from the get go? -> bc QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) return a string and i want to sue Qt dir)
    if(!dir_app.exists())
    {
        qDebug() << "made app folder";
        dir_app.mkpath("."); //create path if its not there? what is this for? shouldnt QStandardPaths::writableLocation(QStandardPaths::AppDataLocation); alwaywas return sth? -> Not always it can return just a location, but it wont make a folder for u
    }

    json_washing_path = dir_app.filePath("washing.json");

    QFile file_json (json_washing_path);
    if(!file_json.exists())
    {
        if(file_json.open(QIODevice::WriteOnly)) { //QFile to prawnuk QIODevice
            file_json.write("{}"); // zeby nie wywalilo bledu ze json pusty
            file_json.close();
        }
    }

    //ADD SAVED.JSON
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
    pants->close();
}

void MainWindow::setItem(QString style, QString name)
{
    get_button()->setStyleSheet(style);
    get_button()->setText("");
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
    //trzeba bedzie zrobic jsona z washing machine w konstruktorze mainwindow
    //zapisac do jsona i w sumie tyle
    //potem w oknie bedziemy loadowac z jsona i wtedy usuwac gdy ktos kliknie w to do:]
    //przy klikaniu trzeba bedzie zapisac path i name do tego jsona

}

