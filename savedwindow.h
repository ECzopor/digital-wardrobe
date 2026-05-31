#ifndef SAVEDWINDOW_H
#define SAVEDWINDOW_H

#include <QDialog>

namespace Ui {
class SavedWindow;
}

class SavedWindow : public QDialog
{
    Q_OBJECT

public:
    explicit SavedWindow(QString json_saved_path, QWidget *parent = nullptr);
    ~SavedWindow();
    void load_widgets();

private:
    Ui::SavedWindow *ui;
    QString json_path;
};

#endif // SAVEDWINDOW_H
