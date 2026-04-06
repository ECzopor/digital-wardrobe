#include "top_picker.h"
#include "ui_top_picker.h"

Top_picker::Top_picker(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Top_picker)
{
    ui->setupUi(this);
    upload = new UploadWindow(this);
    upload->setModal(true);
}

Top_picker::~Top_picker()
{
    delete ui;
    delete upload;
}

void Top_picker::on_adding_top_clicked()
{
    upload->show();
    //copy the path to the \images\tops
    //make the qstring epty again??

    //make your own widget
    //update the widget with image and text

}

