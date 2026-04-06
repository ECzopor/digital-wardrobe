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

private:
    Ui::MyOwnWidget *ui;
};

#endif // MYOWNWIDGET_H
