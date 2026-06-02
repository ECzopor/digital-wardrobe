#include "savedinfo.h"
#include "ui_savedinfo.h"
#include <QFileDialog>

SavedInfo::SavedInfo(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SavedInfo)
{
    ui->setupUi(this);
    pora_roku = "wiosna";
}


SavedInfo::~SavedInfo()
{
    delete ui;
}


void SavedInfo::on_wiosna_button_clicked()
{
    pora_roku = "wiosna";
    ui->wiosna_button->setStyleSheet("background-color: rgb(240, 140, 33);");
}


void SavedInfo::on_lato_button_clicked()
{
    pora_roku = "lato";
    ui->lato_button->setStyleSheet("background-color: rgb(240, 140, 33);");
}


void SavedInfo::on_jesien_button_clicked()
{
    pora_roku = "jesien";
    ui->jesien_button->setStyleSheet("background-color: rgb(240, 140, 33);");
}


void SavedInfo::on_zima_button_clicked()
{
    pora_roku = "zima";
    ui->zima_button->setStyleSheet("background-color: rgb(240, 140, 33);");
}


void SavedInfo::on_lineEdit_editingFinished()
{
    title = ui->lineEdit->text();
}

QString SavedInfo::get_pora_roku()
{
    return pora_roku;
}

QString SavedInfo::get_title()
{
    return title;
}

QString SavedInfo::get_path_name()
{
    return path_name;
}

bool SavedInfo::get_test() const
{
    return this->test;
}

void SavedInfo::on_pushButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,"Wybierz zdjęcie ubrania","","Obrazy (*.png *.jpg *.jpeg)");

    if (!fileName.isEmpty()) {
        test = true;
        path_name = fileName;
        ui->status->setText(fileName);
    }
}

