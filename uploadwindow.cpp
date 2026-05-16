#include "uploadwindow.h"
#include "ui_uploadwindow.h"
#include <QFileDialog>

UploadWindow::UploadWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::UploadWindow)
{
    ui->setupUi(this);
    topname ="";
    path_name="";
}

UploadWindow::~UploadWindow()
{
    delete ui;
}

QString UploadWindow::get_cloth_name()
{
    return topname;
}

QString UploadWindow::get_path_name()
{
    return path_name;
}

void UploadWindow::on_lineEdit_editingFinished()
{
    topname = ui->lineEdit->text();
}

void UploadWindow::change_test(bool x)
{
    test = x;
}
bool UploadWindow::get_test() const
{
    return this->test;
}

void UploadWindow::on_pushButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,"Wybierz zdjęcie ubrania","","Obrazy (*.png *.jpg *.jpeg)");

    if (!fileName.isEmpty()) {
        test = true;
        path_name = fileName;
        ui->status->setText(fileName);
    }
}

