//this is my first project with Qt, therefore I will take some notes (they are NOT AI, I wrote them myslef as exercie; however i did use internet and chatbots to get some of my answers)
//REMBER: to toggle text go to: EDIT ->ADVANCED

//TO DO:
//->LEARN ABOUT JSON
//-> mkae the top/pants/item functions into one
//->figure out the path catching and emiting (top picker) (how to get my white shirt to display in main window??)
//->how to later delte MyOwnWidget (the top gets lost/destroyed/error while making it)
//-> make a look up bar in top picker
//->make function loadClothes from json
//what should be private what not?
//what should be const what not?
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow> //this is a "blueprint" from QT - thank to it main window has status bar and so on
#include "top_picker.h" //this is mine >:]
#include <utility>
#include <vector>
#include "pants_picker.h"
#include "item_picker.h"
#include "savedinfo.h"

QT_BEGIN_NAMESPACE //namespace (like std) but for Ui
namespace Ui {
class MainWindow; //this is not the same class that is below, this one is just for the visuals; no real logic
}
QT_END_NAMESPACE

class MainWindow : public QDialog
{
    Q_OBJECT //so my buttons work; DONT DELETE

public:
    explicit MainWindow(QString app, QString washing, QString saved, QWidget *parent = nullptr);
    ~MainWindow() override; //override, bc QMainWindow also has a destruktor, but we want to use this destruktor
    void set_button(QPushButton* x);
    QPushButton* get_button()const;


private slots: //special QT feature: this etykieta tells the compiler that those functions are used bby buttons
    void setTop (QString style, QString name); //from topPicker
    void setPants (QString style, QString name);
    void setItem (QString style, QString name);

    void on_top_main_clicked();
    void on_top_2_clicked();
    void on_top_3_clicked();

    void on_pants_main_clicked();
    void on_pants_2_clicked();
    void on_pants_3_clicked();

    void on_item_main_clicked();
    void on_item_2_clicked();
    void on_item_3_clicked();

    void on_washButton_clicked();

    void on_saveButton_clicked();

private:
    Ui::MainWindow *ui; //pointer to UI
    Top_picker *top; //pointer to my tops
    Pants_picker *pants;
    Item_picker *item;
    QPushButton *button;
    //FOR WASHING JSON: //TO DO!!! dont reapet the code in tops, just pass the app path in konsturktor
    QString app_path;
    QString json_washing_path;
    //FOR SAVED FITS
    QString json_saved_path;
    std::vector<std::pair<QString, QString>> used; //we will keep the current choice here
    SavedInfo* saved_info;
    QString outfits_image_folder_path;
};
#endif // MAINWINDOW_H
