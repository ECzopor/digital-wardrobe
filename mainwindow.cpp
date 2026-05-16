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
    get_button()->setStyleSheet(style);
    get_button()->setText("");
    //later you need to save style and name to saved.json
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

