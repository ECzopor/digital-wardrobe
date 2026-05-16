#ifndef ITEM_PICKER_H
#define ITEM_PICKER_H

#include <QDialog>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>
#include "uploadwindow.h"

namespace Ui {
class Item_picker;
}

class Item_picker : public QDialog
{
    Q_OBJECT

public:
    explicit Item_picker(QWidget *parent = nullptr);
    ~Item_picker();

signals:
    void widgetItemSelected(QString style, QString name);

private slots:
    void on_adding_item_clicked();
    void handleSelection(QString style, QString name);

private:
    Ui::Item_picker *ui;
    UploadWindow *upload;
    QString app_path;
    QString json_path;
    QString image_folder_path;
    void load_widgets();
};

#endif // ITEM_PICKER_H
