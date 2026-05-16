#ifndef PANTS_PICKER_H
#define PANTS_PICKER_H

#include <QDialog>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>
#include "uploadwindow.h"

namespace Ui {
class Pants_picker;
}

class Pants_picker : public QDialog
{
    Q_OBJECT

public:
    explicit Pants_picker(QWidget *parent = nullptr);
    ~Pants_picker();

signals:
    void widgetPantsSelected(QString style, QString name);

private slots:
    void on_adding_pants_clicked();
    void handleSelection(QString style, QString name);

private:
    Ui::Pants_picker *ui;
    UploadWindow *upload;
    QString app_path;
    QString json_path;
    QString image_folder_path;
    void load_widgets();
};

#endif // PANTS_PICKER_H
