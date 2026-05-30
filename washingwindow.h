#ifndef WASHINGWINDOW_H
#define WASHINGWINDOW_H

#include <QDialog>
#include <QFileInfo>

namespace Ui {
class washingWindow;
}

class washingWindow : public QDialog
{
    Q_OBJECT

public:
    explicit washingWindow(QString json, QWidget *parent = nullptr);
    ~washingWindow();
    void load_widgets();

private:
    Ui::washingWindow *ui;
    QString json_path;
};

#endif // WASHINGWINDOW_H
