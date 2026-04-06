#ifndef TOP_PICKER_H
#define TOP_PICKER_H

#include <QDialog>
#include "uploadwindow.h"

namespace Ui {
class Top_picker;
}

class Top_picker : public QDialog
{
    Q_OBJECT

public:
    explicit Top_picker(QWidget *parent = nullptr);
    ~Top_picker();

private slots:
    void on_adding_top_clicked();

private:
    Ui::Top_picker *ui;
    UploadWindow *upload;
};

#endif // TOP_PICKER_H
