#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <QString>

class Aircraft
{
public:
    Aircraft();
    Aircraft(const QString& type, int year, double fuelPer1000);

    QString type() const;
    int year() const;
    double fuelPer1000() const;

    void setType(const QString& type);
    void setYear(int year);
    void setFuelPer1000(double fuel);

private:
    QString m_type;       // тип самолёта
    int m_year;           // год выпуска
    double m_fuelPer1000; // расход топлива на 1000 км (кг)
};

#endif
