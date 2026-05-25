#ifndef WASHINGWINDOW_H
#define WASHINGWINDOW_H

#include <QDialog>

namespace Ui {
class washingWindow;
}

class washingWindow : public QDialog
{
    Q_OBJECT

public:
    explicit washingWindow(QWidget *parent = nullptr);
    ~washingWindow();

private:
    Ui::washingWindow *ui;
};

#endif // WASHINGWINDOW_H
