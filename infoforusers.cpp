#include "infoforusers.h"
#include "ui_infoforusers.h"

InfoForUsers::InfoForUsers(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::InfoForUsers)
{
    ui->setupUi(this);
}

InfoForUsers::~InfoForUsers()
{
    delete ui;
}
