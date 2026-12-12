#pragma once
#include <iostream>
#include <string>

class Train {
private:
    std::string destination;   // Пункт назначения
    int trainNumber;           // Номер поезда
    std::string departureTime; // Время отправления (формат ЧЧ:ММ)

public:
    Train();
    Train(const std::string& dest, int number, const std::string& time);
    Train(const Train& other);
    ~Train();

    // Getters
    std::string getDestination() const;
    int getTrainNumber() const;
    std::string getDepartureTime() const;

    // Setters
    void setDestination(const std::string& dest);
    void setTrainNumber(int number);
    void setDepartureTime(const std::string& time);

    // Перегрузка операторов
    friend std::ostream& operator<<(std::ostream& os, const Train& train);
    friend std::istream& operator>>(std::istream& is, Train& train);
};