#include "Train.h"
#include "Exceptions.h"
#include <sstream>

Train::Train()
    : destination("Не задан"), trainNumber(0), departureTime("00:00") {
    std::cout << "[Поезд №0] Конструктор без параметров.\n";
}
Train::Train(const std::string& dest, int number, const std::string& time)
    : destination("Не задан"), trainNumber(0), departureTime("00:00") {
    setDestination(dest);
    setTrainNumber(number);
    setDepartureTime(time);
    std::cout << "[Поезд №" << trainNumber << "] Конструктор с параметрами.\n";
}
Train::Train(const Train& other)
    : destination(other.destination), trainNumber(other.trainNumber),
      departureTime(other.departureTime) {
    std::cout << "[Поезд №" << trainNumber << "] Конструктор копирования.\n";
}
Train& Train::operator=(const Train& other) {
    if (this != &other) {
        destination = other.destination;
        trainNumber = other.trainNumber;
        departureTime = other.departureTime;
    }
    return *this;
}
Train::~Train() {
    std::cout << "[Поезд №" << trainNumber << "] Деструктор.\n";
}
std::string Train::getDestination() const { return destination; }
int Train::getTrainNumber() const { return trainNumber; }
std::string Train::getDepartureTime() const { return departureTime; }

void Train::setDestination(const std::string& dest) {
    const std::size_t first = dest.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        throw InvalidInputException("Пункт назначения не может быть пустым.");
    destination = dest.substr(first, dest.find_last_not_of(" \t\r\n") - first + 1);
}
void Train::setTrainNumber(int number) {
    if (number <= 0)
        throw InvalidInputException("Номер поезда должен быть положительным.");
    trainNumber = number;
}
void Train::setDepartureTime(const std::string& time) {
    if (time.size() != 5 || time[2] != ':' ||
        time[0] < '0' || time[0] > '9' || time[1] < '0' || time[1] > '9' ||
        time[3] < '0' || time[3] > '9' || time[4] < '0' || time[4] > '9')
        throw InvalidInputException("Время должно иметь формат ЧЧ:ММ.");
    const int hours = (time[0] - '0') * 10 + time[1] - '0';
    const int minutes = (time[3] - '0') * 10 + time[4] - '0';
    if (hours > 23 || minutes > 59)
        throw InvalidInputException("Допустимое время: от 00:00 до 23:59.");
    departureTime = time;
}
std::ostream& operator<<(std::ostream& os, const Train& train) {
    return os << "Пункт назначения: " << train.destination
              << "\nНомер поезда: " << train.trainNumber
              << "\nВремя отправления: " << train.departureTime;
}
std::istream& operator>>(std::istream& is, Train& train) {
    std::string dest, numberText, time;
    const bool interactive = &is == &std::cin;
    if (interactive) std::cout << "Введите пункт назначения: ";
    if (!std::getline(is, dest)) return is;
    if (interactive) std::cout << "Введите номер поезда: ";
    if (!std::getline(is, numberText)) return is;
    int number;
    std::string extra;
    std::istringstream parser(numberText);
    if (!(parser >> number) || (parser >> extra))
        throw InvalidInputException("Номер поезда должен быть целым числом.");
    if (interactive) std::cout << "Введите время отправления (ЧЧ:ММ): ";
    if (!std::getline(is, time)) return is;
    // Старый объект изменяется только после проверки всех новых полей.
    Train checked(dest, number, time);
    train = checked;
    return is;
}
