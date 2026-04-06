#include "uploadwindow.h"
#include "ui_uploadwindow.h"
#include <QFileDialog>

UploadWindow::UploadWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::UploadWindow)
{
    ui->setupUi(this);
}

UploadWindow::~UploadWindow()
{
    delete ui;
}

QString UploadWindow::get_topname()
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


void UploadWindow::on_pushButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,"Wybierz zdjęcie ubrania","","Obrazy (*.png *.jpg *.jpeg)");

    if (!fileName.isEmpty()) {
        path_name = fileName;
        ui->status->setText(fileName);
    }
}

