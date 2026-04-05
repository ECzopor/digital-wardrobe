#include "pants_picker.h"
#include "ui_pants_picker.h"

Pants_picker::Pants_picker(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Pants_picker)
{
    ui->setupUi(this);
}

Pants_picker::~Pants_picker()
{
    delete ui;
}
