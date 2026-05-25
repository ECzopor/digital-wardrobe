#include "startup.h"
#include "ui_startup.h"

StartUp::StartUp(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::StartUp)
{
    ui->setupUi(this);
    main = nullptr;
    this->showMaximized();
}


StartUp::~StartUp()
{
    if(main)
    {
        delete main;
    }
    delete ui;
}

void StartUp::on_pushButton_clicked()
{
    main = new MainWindow;
    main->showMaximized();
}


void StartUp::on_pushButton_2_clicked()
{
    wash = new washingWindow;
    wash->show();
}

