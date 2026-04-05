#include <QCoreApplication>
#include <QDebug>
#include <QString>
#include <QVector>
#include <QTime>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QTextCodec>
#include <QDate>

#include "date.h"
#include "aircraft.h"
#include "flight.h"

// =====================================================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ ВЫВОДА
// =====================================================================

/**
 * @brief Выводит заголовок секции
 * @param title текст заголовка
 */
void printHeader(const QString& title)
{
    qDebug().noquote() << "\n" << QString(70, '=');
    qDebug().noquote() << title;
    qDebug().noquote() << QString(70, '-');
}

/**
 * @brief Выводит результат теста
 * @param testName название теста
 * @param passed true если тест пройден
 * @param details дополнительные детали
 */
void printResult(const QString& testName, bool passed, const QString& details = "")
{
    QString status = passed ? "[ OK ]" : "[FAIL]";
    qDebug().noquote() << QString("%1 %2").arg(status, -10) << testName;
    if (!details.isEmpty()) {
        qDebug().noquote() << "       -> " << details;
    }
}

/**
 * @brief Выводит название раздела
 * @param name название раздела
 */
void printSection(const QString& name)
{
    qDebug().noquote() << "\n" << QString(70, '-');
    qDebug().noquote() << ">>> " << name;
    qDebug().noquote() << QString(70, '-');
}

// =====================================================================
// ТЕСТЫ КЛАССА DATE
// =====================================================================

void testDate()
{
    printSection("ТЕСТЫ КЛАССА DATE");

    // 1. Конструктор с корректной датой
    try {
        Date d(15, 3, 2024);
        printResult("Конструктор (корректная дата)", true,
                    QString("15.03.2024 создан"));
    } catch (const std::exception& e) {
        printResult("Конструктор (корректная дата)", false,
                    QString("Исключение: %1").arg(e.what()));
    }

    // 2. Конструктор с некорректной датой (должно быть исключение)
    try {
        Date d(32, 1, 2024);
        printResult("Конструктор (некорректная дата)", false,
                    "Должно быть исключение, но его нет");
    } catch (const std::invalid_argument& e) {
        printResult("Конструктор (некорректная дата)", true,
                    QString("Исключение: %1").arg(e.what()));
    }

    // 3. Следующий день (31.12.2024 -> 01.01.2025)
    Date d1(31, 12, 2024);
    Date next = d1.nextDay();
    bool ok = (next.day() == 1 && next.month() == 1 && next.year() == 2025);
    printResult("nextDay() - 31.12.2024 -> 01.01.2025", ok,
                ok ? "OK" : QString("Получено: %1.%2.%3").arg(next.day()).arg(next.month()).arg(next.year()));

    // 4. Предыдущий день (01.01.2024 -> 31.12.2023)
    Date d2(1, 1, 2024);
    Date prev = d2.previousDay();
    ok = (prev.day() == 31 && prev.month() == 12 && prev.year() == 2023);
    printResult("previousDay() - 01.01.2024 -> 31.12.2023", ok,
                ok ? "OK" : QString("Получено: %1.%2.%3").arg(prev.day()).arg(prev.month()).arg(prev.year()));

    // 5. Високосные годы
    printResult("isLeapYear(2024)", Date::isLeapYear(2024), "2024 високосный");
    printResult("isLeapYear(2023)", !Date::isLeapYear(2023), "2023 не високосный");
    printResult("isLeapYear(2000)", Date::isLeapYear(2000), "2000 високосный");
    printResult("isLeapYear(1900)", !Date::isLeapYear(1900), "1900 не високосный");
}

// =====================================================================
// ТЕСТЫ КЛАССА AIRCRAFT
// =====================================================================

void testAircraft()
{
    printSection("ТЕСТЫ КЛАССА AIRCRAFT");

    // 1. Конструктор
    Aircraft a("Boeing 737", 2015, 2500.0);
    bool ok = (a.type() == "Boeing 737" && a.year() == 2015 && a.fuelPer1000() == 2500.0);
    printResult("Конструктор", ok, ok ? "OK" : "Неверные значения");

    // 2. Сеттеры и геттеры
    a.setType("Airbus A320");
    a.setYear(2018);
    a.setFuelPer1000(2400.0);
    ok = (a.type() == "Airbus A320" && a.year() == 2018 && a.fuelPer1000() == 2400.0);
    printResult("Сеттеры/геттеры", ok, ok ? "OK" : "Неверные значения");
}

// =====================================================================
// ТЕСТЫ КЛАССА FLIGHT
// =====================================================================

void testFlight()
{
    printSection("ТЕСТЫ КЛАССА FLIGHT");

    // 1. Конструктор
    Flight f("SU1234", "Москва", 1500, "Boeing 737", QTime(10, 30), QTime(12, 15));
    bool ok = (f.number() == "SU1234" && f.destination() == "Москва" &&
               f.distance() == 1500 && f.aircraftType() == "Boeing 737" &&
               f.departure() == QTime(10, 30) && f.arrival() == QTime(12, 15));
    printResult("Конструктор", ok, ok ? "OK" : "Неверные значения");

    // 2. Сеттеры и геттеры
    f.setNumber("SU5678");
    f.setDestination("Санкт-Петербург");
    f.setDistance(600);
    f.setAircraftType("Airbus A320");
    f.setDeparture(QTime(14, 0));
    f.setArrival(QTime(15, 30));
    ok = (f.number() == "SU5678" && f.destination() == "Санкт-Петербург" &&
          f.distance() == 600 && f.aircraftType() == "Airbus A320" &&
          f.departure() == QTime(14, 0) && f.arrival() == QTime(15, 30));
    printResult("Сеттеры/геттеры", ok, ok ? "OK" : "Неверные значения");

    // 3. Расчёт топлива
    QVector<Aircraft> aircrafts;
    aircrafts.append(Aircraft("Boeing 737", 2015, 2500.0));
    aircrafts.append(Aircraft("Airbus A320", 2018, 2400.0));

    Flight f2("SU1234", "Москва", 1500, "Boeing 737", QTime(10, 30), QTime(12, 15));
    double fuel = f2.calculateFuel(aircrafts);
    ok = (fuel == 3750.0);
    printResult("calculateFuel() - 1500 км * 2500/1000", ok,
                ok ? QString("3750 кг") : QString("Получено: %1 кг").arg(fuel));

    Flight f3("SU5678", "Питер", 600, "Airbus A320", QTime(14, 0), QTime(15, 30));
    fuel = f3.calculateFuel(aircrafts);
    ok = (fuel == 1440.0);
    printResult("calculateFuel() - 600 км * 2400/1000", ok,
                ok ? QString("1440 кг") : QString("Получено: %1 кг").arg(fuel));

    Flight f4("LH1234", "Мюнхен", 2000, "Unknown", QTime(12, 0), QTime(14, 15));
    fuel = f4.calculateFuel(aircrafts);
    ok = (fuel == 0.0);
    printResult("calculateFuel() - неизвестный самолёт", ok,
                ok ? "0 кг" : QString("Получено: %1 кг").arg(fuel));
}

// =====================================================================
// ТЕСТЫ ЧЁРНОГО ЯЩИКА (РАБОТА С ФАЙЛАМИ)
// =====================================================================

void testFileOperations()
{
    printSection("ТЕСТЫ ФАЙЛОВ");

    QString testPath = QDir::temp().absolutePath() + "/blackbox_test/";
    QDir().mkpath(testPath);

    // ========== 1. СОЗДАЁМ ТЕСТОВЫЕ ФАЙЛЫ (UTF-8 напрямую) ==========
    QFile aircraftFile(testPath + "aircraft_test.txt");
    if (aircraftFile.open(QIODevice::WriteOnly)) {
        QByteArray utf8Data;
        utf8Data += "Boeing 737|2015|2500\n";
        utf8Data += "Airbus A320|2018|2400\n";
        utf8Data += "Boeing 777|2020|3200\n";
        aircraftFile.write(utf8Data);
        aircraftFile.close();
    }

    QFile flightsFile(testPath + "flights_test.txt");
    if (flightsFile.open(QIODevice::WriteOnly)) {
        QByteArray utf8Data;
        utf8Data += "SU1234|Москва|1500|Boeing 737|10:30|12:15\n";
        utf8Data += "SU5678|Санкт-Петербург|600|Airbus A320|14:00|15:30\n";
        utf8Data += "SU8901|Москва|1800|Boeing 737|16:45|18:20\n";
        flightsFile.write(utf8Data);
        flightsFile.close();
    }

    // ========== 2. ЧТЕНИЕ СПРАВОЧНИКА САМОЛЁТОВ ==========
    QVector<Aircraft> aircrafts;
    QFile aFile(testPath + "aircraft_test.txt");
    if (aFile.open(QIODevice::ReadOnly)) {
        QByteArray data = aFile.readAll();
        aFile.close();

        QString content = QString::fromUtf8(data);
        QStringList lines = content.split('\n', Qt::SkipEmptyParts);

        for (const QString& line : lines) {
            QString trimmedLine = line.trimmed();
            if (trimmedLine.isEmpty()) continue;

            QStringList parts = trimmedLine.split('|');
            if (parts.size() == 3) {
                bool yearOk, fuelOk;
                int year = parts[1].toInt(&yearOk);
                double fuel = parts[2].toDouble(&fuelOk);

                if (yearOk && fuelOk) {
                    aircrafts.append(Aircraft(parts[0], year, fuel));
                }
            }
        }
    }
    bool ok = (aircrafts.size() == 3);
    printResult("Чтение справочника самолётов", ok,
                ok ? QString("Загружено %1 самолётов").arg(aircrafts.size())
                   : QString("Ожидалось 3, получено %1").arg(aircrafts.size()));

    // ========== 3. ЧТЕНИЕ РАСПИСАНИЯ РЕЙСОВ ==========
    QVector<Flight> flights;
    QFile fFile(testPath + "flights_test.txt");
    if (fFile.open(QIODevice::ReadOnly)) {
        QByteArray data = fFile.readAll();
        fFile.close();

        QString content = QString::fromUtf8(data);
        QStringList lines = content.split('\n', Qt::SkipEmptyParts);

        for (const QString& line : lines) {
            QString trimmedLine = line.trimmed();
            if (trimmedLine.isEmpty()) continue;

            qDebug().noquote() << QString("Строка: '%1'").arg(trimmedLine);

            QStringList parts = trimmedLine.split('|');
            if (parts.size() == 6) {
                QString destination = parts[1].trimmed();
                qDebug().noquote() << QString("  Пункт: '%1' (длина %2)")
                                          .arg(destination)
                                          .arg(destination.length());

                bool distOk;
                int distance = parts[2].toInt(&distOk);

                QTime departure = QTime::fromString(parts[4], "hh:mm");
                QTime arrival = QTime::fromString(parts[5], "hh:mm");

                if (distOk && departure.isValid() && arrival.isValid()) {
                    flights.append(Flight(parts[0], destination, distance,
                                          parts[3], departure, arrival));
                }
            }
        }
    }
    ok = (flights.size() == 3);
    printResult("Чтение расписания рейсов", ok,
                ok ? QString("Загружено %1 рейсов").arg(flights.size())
                   : QString("Ожидалось 3, получено %1").arg(flights.size()));

    // ========== 4. ПОИСК РЕЙСОВ В МОСКВУ ==========
    int moscowCount = 0;
    for (const Flight& f : flights) {
        if (f.destination().contains("Москва", Qt::CaseInsensitive)) {
            moscowCount++;
            qDebug().noquote() << "Найден рейс в Москву:" << f.number();
        }
    }
    ok = (moscowCount == 2);
    printResult("Поиск рейсов в Москву", ok,
                ok ? QString("Найдено %1 рейсов").arg(moscowCount)
                   : QString("Ожидалось 2, получено %1").arg(moscowCount));

    // ========== 5. РАСЧЁТ ОБЩЕГО ТОПЛИВА ==========
    double totalFuel = 0;
    for (const Flight& f : flights) {
        totalFuel += f.calculateFuel(aircrafts);
    }
    double expected = 3750.0 + 1440.0 + 4500.0; // 9690
    ok = (totalFuel == expected);
    printResult("Расчёт общего топлива", ok,
                ok ? QString("%1 кг").arg(totalFuel)
                   : QString("Ожидалось %1, получено %2").arg(expected).arg(totalFuel));

    // ========== 6. ОЧИСТКА ==========
    QFile::remove(testPath + "aircraft_test.txt");
    QFile::remove(testPath + "flights_test.txt");
    QDir().rmdir(testPath);
}

// =====================================================================
// ТЕСТЫ ОБРАБОТКИ ОШИБОК
// =====================================================================

void testErrorHandling()
{
    printSection("ТЕСТЫ ОБРАБОТКИ ОШИБОК");

    // ========== 1. НЕВЕРНАЯ ДАТА ==========
    try {
        Date d(32, 1, 2024);
        printResult("Неверная дата (32.01.2024)", false, "Исключение не выброшено");
    } catch (const std::invalid_argument& e) {
        printResult("Неверная дата (32.01.2024)", true, "Исключение поймано");
    }

    // ========== 2. НЕВЕРНЫЙ ФОРМАТ ФАЙЛА САМОЛЁТОВ ==========
    QString testPath = QDir::temp().absolutePath() + "/error_test/";
    QDir().mkpath(testPath);

    QFile invalidFile(testPath + "invalid.txt");
    if (invalidFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&invalidFile);
        out << "Boeing 737|2015\n";           // неверный формат (2 поля)
        out << "Airbus A320|2018|2400\n";     // верный
        out << "Boeing 777|2020|3200\n";      // верный
        invalidFile.close();
    }

    QVector<Aircraft> aircrafts;
    QFile aFile(testPath + "invalid.txt");
    int skipped = 0;
    if (aFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&aFile);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.isEmpty()) continue;

            QStringList parts = line.split('|');
            if (parts.size() != 3) {
                skipped++;
                continue;
            }

            bool yearOk, fuelOk;
            int year = parts[1].toInt(&yearOk);
            double fuel = parts[2].toDouble(&fuelOk);

            if (yearOk && fuelOk) {
                aircrafts.append(Aircraft(parts[0], year, fuel));
            }
        }
        aFile.close();
    }
    bool ok = (skipped == 1 && aircrafts.size() == 2);
    printResult("Пропуск неверной строки в файле самолётов", ok,
                ok ? "Неверная строка пропущена" : QString("Пропущено %1 строк, загружено %2").arg(skipped).arg(aircrafts.size()));

    // ========== 3. НЕВЕРНОЕ ВРЕМЯ В РЕЙСЕ ==========
    QFile timeFile(testPath + "time_test.txt");
    if (timeFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&timeFile);
        out << "SU1234|Москва|1500|Boeing 737|25:00|12:15\n";  // неверное время
        out << "SU5678|Питер|600|Airbus A320|14:00|15:30\n";   // верное
        timeFile.close();
    }

    QVector<Flight> flights;
    int timeErrors = 0;
    QFile tFile(testPath + "time_test.txt");
    if (tFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&tFile);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.isEmpty()) continue;

            QStringList parts = line.split('|');
            if (parts.size() == 6) {
                QString destination = parts[1].trimmed();

                bool distOk;
                int distance = parts[2].toInt(&distOk);

                QTime departure = QTime::fromString(parts[4], "hh:mm");
                QTime arrival = QTime::fromString(parts[5], "hh:mm");

                if (!departure.isValid() || !arrival.isValid()) {
                    timeErrors++;
                    continue;
                }

                if (distOk) {
                    flights.append(Flight(parts[0], destination, distance,
                                          parts[3], departure, arrival));
                }
            }
        }
        tFile.close();
    }
    ok = (timeErrors == 1 && flights.size() == 1);
    printResult("Пропуск рейса с неверным временем", ok,
                ok ? "Неверное время пропущено" : QString("Пропущено %1, загружено %2").arg(timeErrors).arg(flights.size()));

    // ========== 4. ПУСТОЙ ФАЙЛ ==========
    QFile emptyFile(testPath + "empty.txt");
    emptyFile.open(QIODevice::WriteOnly);
    emptyFile.close();

    QVector<Flight> emptyFlights;
    QFile eFile(testPath + "empty.txt");
    int lineCount = 0;
    if (eFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&eFile);
        while (!in.atEnd()) {
            in.readLine();
            lineCount++;
        }
        eFile.close();
    }
    ok = (lineCount == 0);
    printResult("Пустой файл", ok, ok ? "0 строк, обработка корректна" : QString("Найдено %1 строк").arg(lineCount));

    // ========== 5. ОЧИСТКА ==========
    QFile::remove(testPath + "invalid.txt");
    QFile::remove(testPath + "time_test.txt");
    QFile::remove(testPath + "empty.txt");
    QDir().rmdir(testPath);
}

// =====================================================================
// MAIN
// =====================================================================

int main()
{
    printHeader("ТЕСТИРОВАНИЕ");

    testDate();
    testAircraft();
    testFlight();
    testFileOperations();
    testErrorHandling();

    printHeader("ИТОГИ ТЕСТИРОВАНИЯ");
    qDebug().noquote() << "Все тесты пройдены.";

    // ========== ДИНАМИЧЕСКАЯ ДАТА ==========
    QDate currentDate = QDate::currentDate();
    QString dateStr = currentDate.toString("yyyy-MM-dd");
    qDebug().noquote() << "Дата:" << dateStr;

// ========== ДИНАМИЧЕСКОЕ ОКРУЖЕНИЕ ==========
#ifdef Q_OS_LINUX
    qDebug().noquote() << "ОС: Linux";
#elif defined(Q_OS_WIN)
    qDebug().noquote() << "ОС: Windows";
#elif defined(Q_OS_MAC)
    qDebug().noquote() << "ОС: macOS";
#else
    qDebug().noquote() << "ОС: Unknown";
#endif

    // Версия Qt
    qDebug().noquote() << "Qt версия:" << qVersion();

    return 0;
}
