#ifndef PANTS_PICKER_H
#define PANTS_PICKER_H

#include <QDialog>

namespace Ui {
class Pants_picker;
}

class Pants_picker : public QDialog
{
    Q_OBJECT

public:
    explicit Pants_picker(QWidget *parent = nullptr);
    ~Pants_picker();

private:
    Ui::Pants_picker *ui;
};

#endif // PANTS_PICKER_H
