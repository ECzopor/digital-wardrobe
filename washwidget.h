#ifndef WASHWIDGET_H
#define WASHWIDGET_H

#include <QWidget>

namespace Ui {
class washwidget;
}

class washwidget : public QWidget
{
    Q_OBJECT

public:
    explicit washwidget(QString json, QWidget *parent = nullptr);
    void change_image(QString style);
    QString get_image();
    ~washwidget();

private slots:
    void on_checkBox_checkStateChanged(const Qt::CheckState &arg1);

private:
    Ui::washwidget *ui;
    QString json_washed;
};

#endif // WASHWIDGET_H
