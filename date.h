#ifndef DATE_H
#define DATE_H

class Date {
private:
    int m_day;
    int m_month;
    int m_year;

public:
    // Конструктор с проверкой
    Date(int day, int month, int year);

    int day() const { return m_day; }
    int month() const { return m_month; }
    int year() const { return m_year; }

    Date nextDay() const;
    Date previousDay() const;
    bool isLeap() const;
    int weekNumber() const;
    int daysTillYourBirthday(const Date& birthdayDate) const;
    int duration(const Date& date) const; // разница в днях между текущей датой и переданной датой
    static bool isLeapYear(int year);

private:
    bool isValid() const;              // проверка даты
    static int daysInMonth(int month, int year);
    int daysFromStart() const;         // количество дней от 01.01.0001
};

#endif
