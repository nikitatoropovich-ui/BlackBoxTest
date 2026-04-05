#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "aircraft.h"
#include "flight.h"
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Устанавливаем минимальный размер окна
    this->setMinimumSize(1400, 500);  // ширина 800, высота 400

    // Файловые операции (первый ряд в интерфейсе)
    connect(ui->openAircraftButton, &QPushButton::clicked, this, &MainWindow::onOpenAircraftButton);
    connect(ui->openFlightsButton, &QPushButton::clicked, this, &MainWindow::onOpenFlightsButton);
    connect(ui->saveFlightsButton, &QPushButton::clicked, this, &MainWindow::onSaveFlightsButton);
    // Поиск и действия (второй ряд в интерфейсе)
    connect(ui->searchButton, &QPushButton::clicked, this, &MainWindow::onSearchButton);
    connect(ui->calculateFuelButton, &QPushButton::clicked, this, &MainWindow::onCalculateFuelButton);
    connect(ui->clearSearchButton, &QPushButton::clicked, this, &MainWindow::onClearSearchButton);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onOpenAircraftButton()
{
    // Выбираем файл
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть справочник самолётов", "", "Текстовые файлы (*.txt)");
    if (fileName.isEmpty()) return; // если пользователь нажал "Отмена"

    QFile file(fileName); // открываем файл
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл");
        return;
    }

    m_aircrafts.clear(); // очищаем старый список
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed(); // читаем строку, убираем пробелы
        if (line.isEmpty()) continue;           // пропускаем пустые строки

        QStringList parts = line.split('|');    // разбиваем по разделителю |
        if (parts.size() != 3) {                // должно быть 3 части: тип|год|расход
            qDebug() << "Пропущена некорректная строка:" << line;
            continue;
        }

        // Преобразуем строки в числа
        bool ok;
        int year = parts[1].toInt(&ok);
        if (!ok) {
            qDebug() << "Некорректный год:" << parts[1];
            continue;
        }

        double fuel = parts[2].toDouble(&ok);
        if (!ok) {
            qDebug() << "Некорректный расход:" << parts[2];
            continue;
        }

        // Создаём объект Aircraft и добавляем в вектор
        m_aircrafts.append(Aircraft(parts[0], year, fuel));
    }
    file.close(); // поработали, закрыли

    // Сообщаем об успехе
    QMessageBox::information(this, "Успех", QString("Загружено %1 самолётов").arg(m_aircrafts.size()));
}

void MainWindow::onOpenFlightsButton()
{
    // Выбираем файл
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть расписание рейсов", "", "Текстовые файлы (*.txt)");
    if (fileName.isEmpty()) return;

    QFile file(fileName); // открываем файл
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл");
        return;
    }

    m_flights.clear(); // очищаем старый
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        // Формат: номер|пункт|дальность|тип|вылет|прилёт
        QStringList parts = line.split('|');
        if (parts.size() != 6) {
            qDebug() << "Пропущена некорректная строка:" << line;
            continue;
        }

        bool ok;
        int distance = parts[2].toInt(&ok);
        if (!ok) {
            qDebug() << "Некорректная дальность:" << parts[2];
            continue;
        }

        QTime departure = QTime::fromString(parts[4], "hh:mm");
        QTime arrival = QTime::fromString(parts[5], "hh:mm");

        if (!departure.isValid() || !arrival.isValid()) {
            qDebug() << "Некорректное время:" << parts[4] << parts[5];
            continue;
        }

        // Создаём объект Flight и добавляем в вектор
        m_flights.append(Flight(parts[0], parts[1], distance, parts[3], departure, arrival));
    }
    file.close(); // поработали, закрыли

    m_filteredFlights = m_flights;
    updateTable(m_filteredFlights);

    QMessageBox::information(this, "Успех", QString("Загружено %1 рейсов").arg(m_flights.size()));
}

void MainWindow::updateTable(const QVector<Flight>& flights)
{
    ui->tableWidget->setRowCount(flights.size());
    ui->tableWidget->setColumnCount(7);
    QStringList headers;
    headers << "Номер" << "Пункт назначения" << "Дальность"
            << "Тип самолёта" << "Вылет" << "Прилёт" << "Топливо";
    ui->tableWidget->setHorizontalHeaderLabels(headers);

    // ========== УСТАНОВКА ШИРИНЫ КОЛОНОК ==========
    ui->tableWidget->setColumnWidth(0, 130);    // Номер
    ui->tableWidget->setColumnWidth(1, 300);    // Пункт назначения
    ui->tableWidget->setColumnWidth(2, 170);    // Дальность
    ui->tableWidget->setColumnWidth(3, 200);    // Тип самолёта
    ui->tableWidget->setColumnWidth(4, 150);    // Вылет
    ui->tableWidget->setColumnWidth(5, 150);    // Прилёт
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true); // Топливо

    // Заполняем строки
    for (int i = 0; i < flights.size(); ++i) {
        const Flight& f = flights[i];

        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(f.number()));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(f.destination()));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(f.distance())));
        ui->tableWidget->setItem(i, 3, new QTableWidgetItem(f.aircraftType()));
        ui->tableWidget->setItem(i, 4, new QTableWidgetItem(f.departure().toString("hh:mm")));
        ui->tableWidget->setItem(i, 5, new QTableWidgetItem(f.arrival().toString("hh:mm")));

        double fuel = f.calculateFuel(m_aircrafts);
        ui->tableWidget->setItem(i, 6, new QTableWidgetItem(QString::number(fuel, 'f', 0)));
    }

    // Обновляем метку с топливом
    ui->fuelLabel->setText(QString("Общий расход топлива: %1 кг").arg(calculateTotalFuel()));
}

double MainWindow::calculateTotalFuel() const
{
    double total = 0;
    for (const Flight& f : m_filteredFlights) {
        total += f.calculateFuel(m_aircrafts);
    }
    return total;
}

void MainWindow::onSaveFlightsButton()
{
    if (m_flights.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Нет данных для сохранения");
        return;
    }

    // TODO: реализовать сохранение
    QMessageBox::information(this, "Информация", "Сохранение пока не реализовано");
}

void MainWindow::onSearchButton()
{
    QString searchText = ui->searchEdit->text().trimmed();

    if (searchText.isEmpty()) {
        // Если поле пустое — показываем все рейсы
        m_filteredFlights = m_flights;
    } else {
        // Очищаем отфильтрованный список
        m_filteredFlights.clear();

        // Проходим по всем рейсам
        for (const Flight& f : m_flights) {
            // Если пункт назначения содержит искомый текст (без учёта регистра)
            if (f.destination().contains(searchText, Qt::CaseInsensitive)) {
                m_filteredFlights.append(f);
            }
        }
    }

    // Обновляем таблицу
    updateTable(m_filteredFlights);
}

void MainWindow::onClearSearchButton()
{
    ui->searchEdit->clear();        // очищаем поле поиска
    m_filteredFlights = m_flights;  // показываем все рейсы
    updateTable(m_filteredFlights); // обновляем таблицу
}

void MainWindow::onCalculateFuelButton()
{
    // Просто обновляем таблицу (топливо пересчитается в updateTable)
    updateTable(m_filteredFlights);
}

