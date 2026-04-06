#include "myownwidget.h"
#include "ui_myownwidget.h"

MyOwnWidget::MyOwnWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyOwnWidget)
{
    ui->setupUi(this);
}

MyOwnWidget::~MyOwnWidget()
{
    delete ui;
}
