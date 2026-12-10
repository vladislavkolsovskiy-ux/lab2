#include "Train.h"
#include "Exceptions.h"

// Конструктор по умолчанию
Train::Train() : destination("Unknown"), trainNumber(0), departureTime("00:00") {
    std::cout << "[Train] Default constructor called." << std::endl;
}

// Конструктор с параметрами
Train::Train(const std::string& dest, int number, const std::string& time)
    : destination(dest), trainNumber(number), departureTime(time) {
    std::cout << "[Train] Parameterized constructor called." << std::endl;
    if (number < 0) {
        throw InvalidInputException("Номер поезда не может быть отрицательным");
    }
}

// Конструктор копирования
Train::Train(const Train& other)
    : destination(other.destination), trainNumber(other.trainNumber), departureTime(other.departureTime) {
    std::cout << "[Train] Copy constructor called." << std::endl;
}

// Деструктор
Train::~Train() {
    std::cout << "[Train] Destructor called." << std::endl;
}

// Getters
std::string Train::getDestination() const { return destination; }
int Train::getTrainNumber() const { return trainNumber; }
std::string Train::getDepartureTime() const { return departureTime; }

// Setters
void Train::setDestination(const std::string& dest) { destination = dest; }
void Train::setTrainNumber(int number) {
    if (number < 0) throw InvalidInputException("Номер поезда не может быть отрицательным");
    trainNumber = number;
}
void Train::setDepartureTime(const std::string& time) { departureTime = time; }

// Перегрузка оператора <<
std::ostream& operator<<(std::ostream& os, const Train& train) {
    os << "Пункт назначения: " << train.destination
       << "\nНомер поезда: " << train.trainNumber
       << "\nВремя отправления: " << train.departureTime;
    return os;
}

// Перегрузка оператора >>
std::istream& operator>>(std::istream& is, Train& train) {
    std::cout << "Введите пункт назначения: ";
    std::cin >> train.destination;
    std::cout << "Введите номер поезда: ";
    is >> train.trainNumber;
    if (train.trainNumber < 0) {
        throw InvalidInputException("Номер поезда не может быть отрицательным");
    }
    std::cout << "Введите время отправления (ЧЧ:ММ): ";
    std::cin >> train.departureTime;
    return is;
}