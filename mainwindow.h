#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include "aircraft.h"
#include "flight.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QVector<Aircraft> m_aircrafts;   // справочник самолётов
    QVector<Flight> m_flights;       // расписание рейсов
    QVector<Flight> m_filteredFlights; // отфильтрованные рейсы (для поиска)

    void updateTable(const QVector<Flight>& flights);
    double calculateTotalFuel() const;

private slots:
    void onOpenAircraftButton();
    void onOpenFlightsButton();
    void onSaveFlightsButton();
    void onSearchButton();
    void onCalculateFuelButton();
    void onClearSearchButton();
};
#endif
