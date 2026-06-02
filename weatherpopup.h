#ifndef WEATHERPOPUP_H
#define WEATHERPOPUP_H

#include <QDialog>

namespace Ui {
class WeatherPopUp;
}

class WeatherPopUp : public QDialog
{
    Q_OBJECT

public:
    explicit WeatherPopUp(QByteArray response, QWidget *parent = nullptr);
    ~WeatherPopUp();
    void fill_the_data();

private:
    Ui::WeatherPopUp *ui;
    QByteArray jsonResponse;
};

#endif // WEATHERPOPUP_H
