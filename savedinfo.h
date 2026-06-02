#ifndef SAVEDINFO_H
#define SAVEDINFO_H

#include <QDialog>

namespace Ui {
class SavedInfo;
}

class SavedInfo : public QDialog
{
    Q_OBJECT

public:
    explicit SavedInfo(QWidget *parent = nullptr);
    QString get_title();
    QString get_pora_roku();
    QString get_path_name();
    bool get_test() const;
    ~SavedInfo();

private slots:
    void on_wiosna_button_clicked();

    void on_lato_button_clicked();

    void on_jesien_button_clicked();

    void on_zima_button_clicked();

    void on_lineEdit_editingFinished();

    void on_pushButton_clicked();



private:
    Ui::SavedInfo *ui;
    QString pora_roku;
    QString title;

    QString path_name;
    bool test;
};

#endif // SAVEDINFO_H
