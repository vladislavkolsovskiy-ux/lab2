#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include "Train.h"
#include "TextProcessor.h"
#include "Exceptions.h"

namespace {
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        if (std::cin.eof())
            throw InvalidInputException("Ввод завершён.");
        throw InvalidInputException("Не удалось прочитать строку.");
    }
    return line;
}
int readInt(const std::string& prompt) {
    const std::string line = readLine(prompt);
    std::istringstream parser(line);
    int value;
    std::string extra;
    if (!(parser >> value) || (parser >> extra))
        throw InvalidInputException("Требуется целое число без лишних символов.");
    return value;
}
Train inputTrain() {
    Train train;
    if (!(std::cin >> train))
        throw InvalidInputException("Ввод данных поезда не завершён.");
    return train;
}
}

void addTrain(Train*& trains, int& count, int& capacity) {
    const int position = readInt("Позиция добавления (1-" +
                                 std::to_string(count + 1) + "): ");
    if (position < 1 || position > count + 1)
        throw InvalidInputException("Некорректная позиция добавления.");
    Train newTrain = inputTrain();
    if (count == capacity) {
        if (capacity > std::numeric_limits<int>::max() / 2)
            throw InvalidInputException("Достигнут предел размера массива.");
        const int newCapacity = capacity == 0 ? 1 : capacity * 2;
        Train* expanded = new Train[newCapacity];
        try {
            for (int i = 0; i < count; ++i) expanded[i] = trains[i];
        } catch (...) {
            delete[] expanded;
            throw;
        }
        delete[] trains;
        trains = expanded;
        capacity = newCapacity;
    }
    for (int i = count; i >= position; --i) trains[i] = trains[i - 1];
    trains[position - 1] = newTrain;
    ++count;
    std::cout << "Поезд добавлен на позицию " << position << ".\n";
}
void showAllTrains(const Train* trains, int count) {
    if (count == 0) {
        std::cout << "Список поездов пуст.\n";
        return;
    }
    std::cout << "\n=== Все поезда ===\n";
    for (int i = 0; i < count; ++i)
        std::cout << "\n--- Позиция " << i + 1 << " ---\n" << trains[i] << '\n';
}
void removeTrain(Train* trains, int& count) {
    if (count == 0) throw EmptyContainerException();
    const int index = readInt("Позиция удаляемого поезда (1-" +
                              std::to_string(count) + "): ");
    if (index < 1 || index > count)
        throw InvalidInputException("Некорректная позиция удаления.");
    for (int i = index - 1; i < count - 1; ++i) trains[i] = trains[i + 1];
    --count;
    std::cout << "Поезд удалён.\n";
}
void editTrain(Train* trains, int count) {
    if (count == 0) throw EmptyContainerException();
    const int index = readInt("Позиция редактируемого поезда (1-" +
                              std::to_string(count) + "): ");
    if (index < 1 || index > count)
        throw InvalidInputException("Некорректная позиция редактирования.");
    Train& train = trains[index - 1];
    std::cout << "Текущая запись:\n" << train << '\n'
              << "1. Пункт назначения\n2. Номер поезда\n"
              << "3. Время отправления\n0. Отмена\n";
    const int field = readInt("Что изменить: ");
    switch (field) {
        case 1: train.setDestination(readLine("Новый пункт назначения: ")); break;
        case 2: train.setTrainNumber(readInt("Новый номер поезда: ")); break;
        case 3: train.setDepartureTime(readLine("Новое время (ЧЧ:ММ): ")); break;
        case 0: std::cout << "Редактирование отменено.\n"; return;
        default: throw InvalidInputException("Нет такого поля.");
    }
    std::cout << "Запись изменена.\n";
}
void sortTrains(Train* trains, int count) {
    for (int i = 0; i < count - 1; ++i)
        for (int j = 0; j < count - i - 1; ++j)
            if (trains[j].getTrainNumber() > trains[j + 1].getTrainNumber()) {
                Train temporary(trains[j]);
                trains[j] = trains[j + 1];
                trains[j + 1] = temporary;
            }
    std::cout << "Поезда упорядочены по номерам.\n";
}
void findTrain(const Train* trains, int count) {
    if (count == 0) throw EmptyContainerException();
    const int number = readInt("Номер поезда для поиска: ");
    if (number <= 0) throw InvalidInputException("Номер должен быть положительным.");
    for (int i = 0; i < count; ++i)
        if (trains[i].getTrainNumber() == number) {
            std::cout << "Найденный поезд:\n" << trains[i] << '\n';
            return;
        }
    throw NotFoundException("Поезд №" + std::to_string(number));
}
void processText() {
    const std::string file = readLine("Имя текстового файла в кодировке UTF-8: ");
    const int words = readInt("Количество слов в предложении: ");
    TextProcessor processor(file, words);
    std::cout << "Предложения с количеством слов " << words << ":\n";
    const std::size_t count = processor.printMatchingSentences(std::cout);
    if (count == 0) std::cout << "Подходящих предложений нет.\n";
    else std::cout << "Найдено предложений: " << count << '\n';
}
int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    Train* trains = nullptr;
    int count = 0, capacity = 0;
    bool running = true;
    while (running) {
        std::cout << "\n=== Управление поездами. Вариант 9 ===\n"
                  << "1. Добавить поезд\n2. Показать все поезда\n"
                  << "3. Найти поезд по номеру\n4. Упорядочить по номерам\n"
                  << "5. Удалить поезд\n6. Редактировать поезд\n"
                  << "7. Обработка текста из файла\n0. Выход\n";
        try {
            switch (readInt("Выбор: ")) {
                case 1: addTrain(trains, count, capacity); break;
                case 2: showAllTrains(trains, count); break;
                case 3: findTrain(trains, count); break;
                case 4: sortTrains(trains, count); break;
                case 5: removeTrain(trains, count); break;
                case 6: editTrain(trains, count); break;
                case 7: processText(); break;
                case 0: running = false; break;
                default: throw InvalidInputException("Нет такого пункта меню.");
            }
        } catch (const std::exception& error) {
            std::cout << "Исключение: " << error.what() << '\n';
            if (std::cin.eof()) running = false;
        }
    }
    delete[] trains;
    std::cout << "Программа завершена.\n";
    return 0;
}
