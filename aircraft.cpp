#include "aircraft.h"

Aircraft::Aircraft()
    : m_year(0)
    , m_fuelPer1000(0.0)
{}

Aircraft::Aircraft(const QString& type, int year, double fuelPer1000)
    : m_type(type)
    , m_year(year)
    , m_fuelPer1000(fuelPer1000)
{}

QString Aircraft::type() const { return m_type; }
int Aircraft::year() const { return m_year; }
double Aircraft::fuelPer1000() const { return m_fuelPer1000; }

void Aircraft::setType(const QString& type) { m_type = type; }
void Aircraft::setYear(int year) { m_year = year; }
void Aircraft::setFuelPer1000(double fuel) { m_fuelPer1000 = fuel; }
