#include "myownwidget.h"
#include "ui_myownwidget.h"

MyOwnWidget::MyOwnWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyOwnWidget)
{
    ui->setupUi(this);
}

MyOwnWidget::~MyOwnWidget()
{
    delete ui;
}


void MyOwnWidget::change_image(QString path)
{
    //url to keyword z CSS
    QString ans = "border-image: url(" + path + ")";
    ui->pushButton->setStyleSheet(ans);
    //i want to change the style sheet of the pushButton to be like border-image:path
    //ig i could go to the file myownwidget and change the line: <string notr="true">border-image: url(:/images/kratka.jpg);</string> but that seems VERY risky, maybe there is a way to do it atuomaticlly?
    //maybe i can use the: QApplication::setStyleSheet()
}
void MyOwnWidget::change_name(QString name)
{
    //i want to change the label to be the name
    ui->label->setText(name);
}
void MyOwnWidget::on_pushButton_clicked()
{
    QString style = ui->pushButton->styleSheet();
    QString name = ui->label->text();
    emit selected(style, name);



    //QString ans = ui->pushButton->styleSheet();
    //ans = ans.slice()//Qstring
    //we still need to somehow save it
    //maybe an alternative version is to somehow send a signal when closing?
    //will have a list of all choosen tops and then if the user clicks save the list will get added to the saved.json?



    //1) save the widget somehow: bc we want the acces to the name and image?
    //         (you will need to check if anythign was choose, set null in constructor, and then check in main if its not null)
    //          (you will also need this to save the fav fits so keep this in mind)
    //2) close the top picker
    //3) set the image of the button in main window
    //4) remember that this is a kid of toppicker (will deleting top destroy this?
    //5)HOW TO KNOW WHICH BUTTON'S IMAGE TO CHANGE

}

