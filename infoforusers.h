#ifndef INFOFORUSERS_H
#define INFOFORUSERS_H

#include <QDialog>

namespace Ui {
class InfoForUsers;
}

class InfoForUsers : public QDialog
{
    Q_OBJECT

public:
    explicit InfoForUsers(QWidget *parent = nullptr);
    ~InfoForUsers();

private:
    Ui::InfoForUsers *ui;
};

#endif // INFOFORUSERS_H
