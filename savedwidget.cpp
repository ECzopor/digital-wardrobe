#include "savedwidget.h"
#include "ui_savedwidget.h"

SavedWidget::SavedWidget(QString json, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SavedWidget)
{
    ui->setupUi(this);
    this->setAutoFillBackground(true); //for the background
    json_path = json;
}

SavedWidget::~SavedWidget()
{
    delete ui;
}

void SavedWidget::change_title(QString str)
{
    ui->pushButton->setText(str);
}

void SavedWidget::change_dsc(QString str)
{
    ui->label_2->setText(str);
    ui->label_2->setWordWrap(true);
}

void SavedWidget::change_style_sheet(QString str)
{
    ui->label_2->setStyleSheet(str);
}

void SavedWidget::change_outfit_pic(QString str)
{
    qDebug() << "we are here and: " << str << '\n';
    ui->pushButton_2->setStyleSheet(str);
}

void SavedWidget::on_pushButton_clicked()
{
    example = new SavedExapmle(json_path, ui->pushButton->text(), this);
    example->show();

}

