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
    explicit washwidget(QWidget *parent = nullptr);
    ~washwidget();

private slots:
    void on_checkBox_checkStateChanged(const Qt::CheckState &arg1);

private:
    Ui::washwidget *ui;
};

#endif // WASHWIDGET_H
