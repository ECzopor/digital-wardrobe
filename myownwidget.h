#ifndef MYOWNWIDGET_H
#define MYOWNWIDGET_H

#include <QWidget>

namespace Ui {
class MyOwnWidget;
}

class MyOwnWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MyOwnWidget(QWidget *parent = nullptr);
    ~MyOwnWidget();
    void change_image(QString path);
    void change_name(QString name);

signals:
    void selected(QString style, QString name);

private slots:
    void on_pushButton_clicked();

private:
    Ui::MyOwnWidget *ui;
    //should i add pointers to the pushBottom and label - esp bc i want to chang ehtem? if so how can i get a pointr to a label? NO YOU DONT! DONT FORGET about the UI namespsace!

};

#endif // MYOWNWIDGET_H
