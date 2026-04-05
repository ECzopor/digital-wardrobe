#ifndef TOP_PICKER_H
#define TOP_PICKER_H

#include <QDialog>

namespace Ui {
class Top_picker;
}

class Top_picker : public QDialog
{
    Q_OBJECT

public:
    explicit Top_picker(QWidget *parent = nullptr);
    ~Top_picker();

private:
    Ui::Top_picker *ui;
};

#endif // TOP_PICKER_H
