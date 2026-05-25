#include "washingwindow.h"
#include "ui_washingwindow.h"

washingWindow::washingWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::washingWindow)
{
    ui->setupUi(this);
}

washingWindow::~washingWindow()
{
    delete ui;
}
