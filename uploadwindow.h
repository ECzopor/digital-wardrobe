#ifndef UPLOADWINDOW_H
#define UPLOADWINDOW_H

#include <QDialog>

namespace Ui {
class UploadWindow;
}

class UploadWindow : public QDialog
{
    Q_OBJECT

public:
    explicit UploadWindow(QWidget *parent = nullptr);
    ~UploadWindow();
    QString get_topname(); //getter for safty:]
    QString get_path_name();

private slots:
    void on_lineEdit_editingFinished();

    void on_pushButton_clicked();

private:
    Ui::UploadWindow *ui;
    QString topname;
    QString path_name;
};

#endif // UPLOADWINDOW_H
