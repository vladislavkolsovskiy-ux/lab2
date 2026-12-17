#pragma once
#include <iostream>
#include <string>

class Train {
private:
    std::string destination;
    int trainNumber;
    std::string departureTime;
public:
    Train();
    Train(const std::string& dest, int number, const std::string& time);
    Train(const Train& other);
    Train& operator=(const Train& other);
    ~Train();

    std::string getDestination() const;
    int getTrainNumber() const;
    std::string getDepartureTime() const;
    void setDestination(const std::string& dest);
    void setTrainNumber(int number);
    void setDepartureTime(const std::string& time);

    friend std::ostream& operator<<(std::ostream& os, const Train& train);
    friend std::istream& operator>>(std::istream& is, Train& train);
};

// Имя TRAIN из задания доступно без изменения названия существующего класса.
using TRAIN = Train;
