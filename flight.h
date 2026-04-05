#ifndef FLIGHT_H
#define FLIGHT_H

#include <QString>
#include <QTime>

class Aircraft;

class Flight
{
public:
    Flight();
    Flight(const QString& number, const QString& destination, int distance,
           const QString& aircraftType, const QTime& departure, const QTime& arrival);

    QString number() const;
    QString destination() const;
    int distance() const;
    QString aircraftType() const;
    QTime departure() const;
    QTime arrival() const;

    void setNumber(const QString& number);
    void setDestination(const QString& destination);
    void setDistance(int distance);
    void setAircraftType(const QString& type);
    void setDeparture(const QTime& time);
    void setArrival(const QTime& time);

    // Расчёт топлива для этого рейса (нужен справочник самолётов)
    double calculateFuel(const QVector<Aircraft>& aircrafts) const;

private:
    QString m_number;       // номер рейса
    QString m_destination;  // пункт назначения
    int m_distance;         // дальность (км)
    QString m_aircraftType; // тип самолёта
    QTime m_departure;      // время вылета
    QTime m_arrival;        // время прилёта
};

#endif
