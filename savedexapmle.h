#ifndef SAVEDEXAPMLE_H
#define SAVEDEXAPMLE_H

#include <QDialog>

namespace Ui {
class SavedExapmle;
}

class SavedExapmle : public QDialog
{
    Q_OBJECT

public:
    explicit SavedExapmle(QString json, QString str, QWidget *parent = nullptr);
    void load_images();
    ~SavedExapmle();

private:
    Ui::SavedExapmle *ui;
    QString json_path;
    QString title;

};

#endif // SAVEDEXAPMLE_H
