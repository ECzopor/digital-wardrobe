#include "washwidget.h"
#include "ui_washwidget.h"

washwidget::washwidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::washwidget)
{
    ui->setupUi(this);
}

washwidget::~washwidget()
{
    delete ui;
}

void washwidget::on_checkBox_checkStateChanged(const Qt::CheckState &arg1)
{
    //tu zrob  tak ze zniknie z widgets i zniknie z jsona
}

