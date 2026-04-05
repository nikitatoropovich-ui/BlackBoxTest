#include "date.h"
#include <stdexcept>

// Индекс с 0 для невисокосного года
const int DAYS_IN_MONTH[] = {31, 28, 31, 30, 31, 30,
                             31, 31, 30, 31, 30, 31};

const int DAYS_BEFORE_MONTH[] = {0, 31, 59, 90, 120, 151,
                                 181, 212, 243, 273, 304, 334};

// статический метод (по формуле Зеллера)
static int dayOfWeek(int year, int month, int day)
{
    // Январь и февраль считаем как 13-й и 14-й месяц ПРЕДЫДУЩЕГО года (так надо)
    if (month < 3) {
        month += 12;
        year -= 1;
    }

    int k = year % 100; // k = две последние цифры года
    int j = year / 100; // j = век (первые две цифры года)

    int h = (day + 13 * (month + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7; // Результат h даёт 0 = суббота, 1 = воскресенье, ..., 6 = пятница
    return (h + 5) % 7; // Преобразуем к нужному формату: 0 = понедельник, ..., 6 = воскресенье
}

/*По стандарту ISO 8601 год имеет 53 недели, если:
1. Он начинается в четверг
2. Он високосный и начинается в среду
Во всех остальных случаях — 52 недели*/
static int weeksInYear(int year)
{
    int jan1Weekday = dayOfWeek(year, 1, 1);  // день недели 1 января
    // 3 = четверг (0=пн, 1=вт, 2=ср, 3=чт)
    if (jan1Weekday == 3) return 53;
    // 2 = среда, и год високосный
    if (Date::isLeapYear(year) && jan1Weekday == 2) return 53;
    return 52;
}

bool Date::isLeapYear(int year) //високосный ли
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0); // По правилу григорианского календаря
}

/**
* Возвращает количество дней в указанном месяце с учётом високосности года.
* @param month месяц (1-12)
* @param year  год (полный, например 2026)
* @return количество дней (28, 29, 30 или 31)
*
* @note Для февраля в високосный год возвращает 29, иначе — значение из таблицы DAYS_IN_MONTH.*/
int Date::daysInMonth(int month, int year)
{
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return DAYS_IN_MONTH[month - 1];
}

bool Date::isValid() const
{
    if (m_year < 1) return false;
    if (m_month < 1 || m_month > 12) return false;
    if (m_day < 1 || m_day > daysInMonth(m_month, m_year)) return false;
    return true;
}

Date::Date(int day, int month, int year)
    : m_day(day), m_month(month), m_year(year)
{
    if (!isValid()) {
        throw std::invalid_argument("Invalid date");
    }
}

int Date::daysFromStart() const
{
    // База: каждый год по 365 дней
    int days = m_year * 365;
    days += (m_year - 1) / 4;
    days -= (m_year - 1) / 100;
    days += (m_year - 1) / 400;

    // Добавляем дни за полные месяцы текущего года
    days += DAYS_BEFORE_MONTH[m_month - 1];

    // Если год високосный и мы уже прошли февраль — добавляем день
    if (m_month > 2 && isLeapYear(m_year)) {
        days += 1;
    }

    // Добавляем дни текущего месяца (день 1 = 0 дней прошло)
    days += m_day - 1;

    return days;
}

Date Date::nextDay() const
{
    int day = m_day + 1;
    int month = m_month;
    int year = m_year;

    if (day > daysInMonth(month, year)) {
        day = 1;
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }

    return Date(day, month, year);
}

Date Date::previousDay() const
{
    int day = m_day - 1;
    int month = m_month;
    int year = m_year;

    // Проверяем, не вышли ли в предыдущий месяц
    if (day < 1) {
        month--;
        // Проверяем, не вышли ли в предыдущий год
        if (month < 1) {
            month = 12;
            year--;
        }
        // Устанавливаем последний день предыдущего месяца
        day = daysInMonth(month, year);
    }

    return Date(day, month, year);
}

bool Date::isLeap() const
{
    return isLeapYear(m_year);
}

int Date::duration(const Date& date) const // разница между двумя датами
{
    return date.daysFromStart() - daysFromStart();
}

int Date::daysTillYourBirthday(const Date& birthdayDate) const
{
    // Пробуем день рождения в текущем году
    Date thisYearBirthday(birthdayDate.day(),
                          birthdayDate.month(),
                          m_year);

    int diff = thisYearBirthday.daysFromStart() - daysFromStart();

    // Если день рождения уже был в этом году (diff отрицательный)
    if (diff < 0) {
        // Берём день рождения следующего года
        Date nextYearBirthday(birthdayDate.day(),
                              birthdayDate.month(),
                              m_year + 1);
        return nextYearBirthday.daysFromStart() - daysFromStart();
    }

    return diff;
}

/**
 * Возвращает номер недели в году по стандарту ISO 8601.
 * Правила:
 * - Неделя начинается с понедельника
 * - Первая неделя года — та, в которой есть первый четверг
 * - Неделя может относиться к предыдущему или следующему году
 *
 * Алгоритм:
 * 1. Вычисляем день года (1-365/366)
 * 2. Определяем день недели 1 января
 * 3. Вычисляем, сколько дней до первого четверга года
 * 4. Если текущая дата раньше первого четверга — она относится к прошлому году
 * 5. Иначе вычисляем номер недели: (день года - смещение) / 7 + 1
 * 6. Проверяем, не вышли ли за пределы последней недели года
 *
 * @return номер недели (1-53)
 * @see dayOfWeek()
 * @see weeksInYear()
 */
int Date::weekNumber() const
{
    // DAYS_BEFORE_MONTH[month-1] — дни до начала текущего месяца
    // + m_day — добавляем текущий день
    int dayOfYear = DAYS_BEFORE_MONTH[m_month - 1] + m_day;

    if (m_month > 2 && isLeapYear(m_year)) { // коррекция для високосного года, где пройденный февраль => + день
        dayOfYear++;
    }

    int jan1Weekday = dayOfWeek(m_year, 1, 1); //день недели 1-го января, где возвращает 0 = пн, ..., 6 = вс

    // ----------------------------------------------------------
    // Шаг 4: Сколько дней до первого четверга года
    // Четверг = 3 (в нашей системе)
    int daysToFirstThursday;
    if (jan1Weekday <= 3) {
        // Если 1 января не позже четверга, первый четверг в этом году
        // Например: 1 января = понедельник (0) → до четверга 3 дня
        daysToFirstThursday = 3 - jan1Weekday;
    } else {
        // Если 1 января позже четверга (пятница, суббота, воскресенье),
        // первый четверг будет в следующем году
        // Например: 1 января = пятница (4) → до следующего четверга 6 дней
        daysToFirstThursday = 3 - jan1Weekday + 7;
    }

    // Шаг 5: Проверка — не относится ли дата к прошлому году
    // ----------------------------------------------------------
    // Если день года меньше или равен дням до первого четверга,
    // значит мы ещё не дошли до первой недели нового года.
    // Такая дата относится к последней неделе предыдущего года.
    if (dayOfYear <= daysToFirstThursday) {
        return weeksInYear(m_year - 1);
    }

    // Шаг 6: Вычисление номера недели
    // ----------------------------------------------------------
    // dayOfYear - daysToFirstThursday — вычитаем дни до первой недели
    // -1 — корректировка для правильного деления
    // /7 — получаем количество полных недель
    // +1 — возвращаем отнятый, т.к. недели считаются с 1, а не с 0
    int weekNum = (dayOfYear - daysToFirstThursday - 1) / 7 + 1;

    // Шаг 7: Проверка — не залезли ли в следующий год
    // ----------------------------------------------------------
    // Иногда номер недели может получиться больше, чем реальное
    // количество недель в году (например, 31 декабря может
    // относиться к 1-й неделе следующего года)
    int lastWeek = weeksInYear(m_year);
    if (weekNum > lastWeek) {
        return 1;  // первая неделя следующего года
    }

    // Всё в порядке — возвращаем вычисленный номер
    return weekNum;
}
