#include "flight.h"
#include "aircraft.h"
#include <QVector>

Flight::Flight()
    : m_distance(0)
{}

Flight::Flight(const QString& number, const QString& destination, int distance,
               const QString& aircraftType, const QTime& departure, const QTime& arrival)
    : m_number(number)
    , m_destination(destination)
    , m_distance(distance)
    , m_aircraftType(aircraftType)
    , m_departure(departure)
    , m_arrival(arrival)
{}

QString Flight::number() const { return m_number; }
QString Flight::destination() const { return m_destination; }
int Flight::distance() const { return m_distance; }
QString Flight::aircraftType() const { return m_aircraftType; }
QTime Flight::departure() const { return m_departure; }
QTime Flight::arrival() const { return m_arrival; }

void Flight::setNumber(const QString& number) { m_number = number; }
void Flight::setDestination(const QString& destination) { m_destination = destination; }
void Flight::setDistance(int distance) { m_distance = distance; }
void Flight::setAircraftType(const QString& type) { m_aircraftType = type; }
void Flight::setDeparture(const QTime& time) { m_departure = time; }
void Flight::setArrival(const QTime& time) { m_arrival = time; }

double Flight::calculateFuel(const QVector<Aircraft>& aircrafts) const
{
    // Ищем самолёт по типу
    for (const Aircraft& a : aircrafts) {
        if (a.type() == m_aircraftType) {
            // Расход = (дальность / 1000) * расход_на_1000_км
            return (static_cast<double>(m_distance) / 1000.0) * a.fuelPer1000();
        }
    }
    return 0.0;  // если самолёт не найден
}
