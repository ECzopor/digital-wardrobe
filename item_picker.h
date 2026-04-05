#ifndef ITEM_PICKER_H
#define ITEM_PICKER_H

#include <QDialog>

namespace Ui {
class Item_picker;
}

class Item_picker : public QDialog
{
    Q_OBJECT

public:
    explicit Item_picker(QWidget *parent = nullptr);
    ~Item_picker();

private:
    Ui::Item_picker *ui;
};

#endif // ITEM_PICKER_H
