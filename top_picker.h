#ifndef TOP_PICKER_H
#define TOP_PICKER_H

#include <QDialog>
#include <QStandardPaths>
//"Returns a directory location where persistent application data can be stored. This is an application-specific directory." - from https://doc.qt.io
#include <QDir>
//"A QDir is used to manipulate path names, access information regarding paths and files, and manipulate the underlying file system." - from https://doc.qt.io
#include <QFileInfo>
//"QFileInfo provides information about a file system entry, such as its name, path, access rights and whether it is a regular file, directory or symbolic link." - form https://doc.qt.io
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
    void load_widgets(); //maybe i should make this private??

signals:
    void widgetTopSelected(QString style, QString name);

private slots:
    void handleSelection(QString style, QString name); //from myOwnWidget
    void on_adding_top_clicked();

private:
    Ui::Top_picker *ui;
    UploadWindow *upload;
    QString app_path;
    QString json_path;
    QString image_folder_path;
};

#endif // TOP_PICKER_H
