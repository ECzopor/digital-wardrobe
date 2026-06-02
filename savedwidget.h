#ifndef SAVEDWIDGET_H
#define SAVEDWIDGET_H

#include <QWidget>
#include "savedexapmle.h"

namespace Ui {
class SavedWidget;
}

class SavedWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SavedWidget(QString json, QWidget *parent = nullptr);
    void change_title(QString str);
    void change_dsc(QString str);
    void change_style_sheet(QString str);
    void change_outfit_pic(QString str);

    ~SavedWidget();

private slots:
    void on_pushButton_clicked();

private:
    Ui::SavedWidget *ui;
    QString json_path;
    SavedExapmle* example;
};

#endif // SAVEDWIDGET_H
