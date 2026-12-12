#include <iostream>
#include <limits>
#include <cstdlib>
#include "Train.h"
#include "Exceptions.h"

// Вспомогательная функция: очистка буфера ввода
void clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Вспомогательная функция: ввод поезда с клавиатуры
Train inputTrain() {
    Train t;
    std::cin >> t;
    return t;
}

// Добавление поезда на любую позицию
void addTrain(Train*& trains, int& count, int& capacity) {
    int position;
    std::cout << "Введите позицию для добавления (1-" << count + 1 << "): ";
    std::cin >> position;
    clearInputBuffer();

    if (position < 1 || position > count + 1) {
        throw InvalidInputException("Некорректная позиция");
    }

    // Расширяем массив при необходимости
    if (count == capacity) {
        capacity = capacity == 0 ? 1 : capacity * 2;
        Train* newTrains = new Train[capacity];
        for (int i = 0; i < count; ++i) {
            newTrains[i] = trains[i];
        }
        delete[] trains;
        trains = newTrains;
    }

    // Вводим новый поезд
    Train newTrain = inputTrain();

    // Сдвигаем элементы вправо, начиная с конца
    for (int i = count; i >= position; --i) {
        trains[i] = trains[i - 1];
    }

    // Вставляем новый поезд
    trains[position - 1] = newTrain;
    count++;

    std::cout << "Поезд добавлен на позицию " << position << ".\n";
}

// Удаление поезда по индексу
void removeTrain(Train*& trains, int& count) {
    if (count == 0) {
        throw EmptyContainerException();
    }

    int index;
    std::cout << "Введите номер поезда для удаления (1-" << count << "): ";
    std::cin >> index;
    clearInputBuffer();

    if (index < 1 || index > count) {
        throw InvalidInputException("Некорректный индекс");
    }

    // Сдвигаем элементы влево
    for (int i = index - 1; i < count - 1; ++i) {
        trains[i] = trains[i + 1];
    }
    count--;

    std::cout << "Поезд удалён.\n";
}

// Редактирование поезда
void editTrain(Train* trains, int count) {
    if (count == 0) {
        throw EmptyContainerException();
    }

    int index;
    std::cout << "Введите номер поезда для редактирования (1-" << count << "): ";
    std::cin >> index;
    clearInputBuffer();

    if (index < 1 || index > count) {
        throw InvalidInputException("Некорректный индекс");
    }

    Train& t = trains[index - 1];
    std::cout << "\nТекущие данные поезда:\n" << t << "\n\n";
    std::cout << "Что изменить?\n";
    std::cout << "1. Пункт назначения\n";
    std::cout << "2. Номер поезда\n";
    std::cout << "3. Время отправления\n";
    std::cout << "0. Отмена\n";
    std::cout << "Выбор: ";

    int choice;
    std::cin >> choice;
    clearInputBuffer();

    switch (choice) {
        case 1: {
            std::string dest;
            std::cout << "Новый пункт назначения: ";
            std::cin >> dest;
            t.setDestination(dest);
            std::cout << "Пункт назначения изменён.\n";
            break;
        }
        case 2: {
            int num;
            std::cout << "Новый номер поезда: ";
            std::cin >> num;
            t.setTrainNumber(num);
            std::cout << "Номер поезда изменён.\n";
            break;
        }
        case 3: {
            std::string time;
            std::cout << "Новое время отправления (ЧЧ:ММ): ";
            std::cin >> time;
            t.setDepartureTime(time);
            std::cout << "Время отправления изменено.\n";
            break;
        }
        case 0:
            std::cout << "Редактирование отменено.\n";
            break;
        default:
            std::cout << "Неизвестный выбор.\n";
            break;
    }
}

// Сортировка по номерам поездов (пузырьковая)
void sortTrains(Train* trains, int count) {
    if (count <= 1) {
        std::cout << "Сортировка не требуется.\n";
        return;
    }

    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (trains[j].getTrainNumber() > trains[j + 1].getTrainNumber()) {
                Train temp = trains[j];
                trains[j] = trains[j + 1];
                trains[j + 1] = temp;
            }
        }
    }

    std::cout << "Поезда отсортированы по номерам.\n";
}

// Поиск поезда по номеру
void findTrain(Train* trains, int count) {
    if (count == 0) {
        throw EmptyContainerException();
    }

    int number;
    std::cout << "Введите номер поезда для поиска: ";
    std::cin >> number;
    clearInputBuffer();

    bool found = false;
    for (int i = 0; i < count; ++i) {
        if (trains[i].getTrainNumber() == number) {
            std::cout << "\n--- Найденный поезд ---\n";
            std::cout << trains[i] << "\n";
            found = true;
            break;
        }
    }

    if (!found) {
        throw NotFoundException("Поезд с номером " + std::to_string(number));
    }
}

// Вывод всех поездов
void showAllTrains(Train* trains, int count) {
    if (count == 0) {
        std::cout << "Список поездов пуст.\n";
        return;
    }

    std::cout << "\n=== Все поезда ===\n";
    for (int i = 0; i < count; ++i) {
        std::cout << "\n--- Поезд #" << i + 1 << " ---\n";
        std::cout << trains[i] << "\n";
    }
    std::cout << "==================\n";
}

int main() {
    system("chcp 65001");

    Train* trains = nullptr;
    int count = 0;
    int capacity = 0;

    int choice = 0;

    do {
        std::cout << "\n=== Train Management System ===\n";
        std::cout << "1. Добавить поезд\n";
        std::cout << "2. Показать все поезда\n";
        std::cout << "3. Найти поезд по номеру\n";
        std::cout << "4. Сортировать по номерам\n";
        std::cout << "5. Удалить поезд\n";
        std::cout << "6. Редактировать поезд\n";
        std::cout << "7. Обработка текста (Day 3)\n";
        std::cout << "0. Выход\n";
        std::cout << "Выбор: ";
        std::cin >> choice;
        clearInputBuffer();

        try {
            switch (choice) {
                case 1: addTrain(trains, count, capacity); break;
                case 2: showAllTrains(trains, count); break;
                case 3: findTrain(trains, count); break;
                case 4: sortTrains(trains, count); break;
                case 5: removeTrain(trains, count); break;
                case 6: editTrain(trains, count); break;
                case 7:
                    std::cout << "Обработка текста будет реализована в День 3.\n";
                    break;
                case 0:
                    std::cout << "Выход из программы...\n";
                    break;
                default:
                    std::cout << "Неверный выбор. Попробуйте снова.\n";
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "Исключение: " << e.what() << std::endl;
        }
    } while (choice != 0);

    delete[] trains;
    return 0;
}