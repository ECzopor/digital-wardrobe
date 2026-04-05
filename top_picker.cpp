#include "top_picker.h"
#include "ui_top_picker.h"

Top_picker::Top_picker(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Top_picker)
{
    ui->setupUi(this);
}

Top_picker::~Top_picker()
{
    delete ui;
}
