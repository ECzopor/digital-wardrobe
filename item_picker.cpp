#include "item_picker.h"
#include "ui_item_picker.h"

Item_picker::Item_picker(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Item_picker)
{
    ui->setupUi(this);
}

Item_picker::~Item_picker()
{
    delete ui;
}
