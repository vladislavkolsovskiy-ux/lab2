#include <iostream>
#include <limits>
#include <cstdlib>
#include "Train.h"
#include "Exceptions.h"

int main() {
    system("chcp 65001");

    Train* trains = nullptr;  // Динамический массив
    int count = 0;            // Текущее количество поездов
    int capacity = 0;         // Текущая ёмкость массива

    int choice = 0;

    do {
        std::cout << "\n=== Train Management System ===\n";
        std::cout << "1. Add train\n";
        std::cout << "2. Show all trains\n";
        std::cout << "3. Find train by number\n";
        std::cout << "4. Sort by train number\n";
        std::cout << "5. Remove train\n";
        std::cout << "6. Text processing (Day 3)\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose an option: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try {
            switch (choice) {
                case 1: {
                    // Добавление поезда
                    if (count == capacity) {
                        capacity = capacity == 0 ? 1 : capacity * 2;
                        Train* newTrains = new Train[capacity];
                        for (int i = 0; i < count; ++i) {
                            newTrains[i] = trains[i];
                        }
                        delete[] trains;
                        trains = newTrains;
                    }
                    Train t;
                    std::cin >> t;
                    trains[count++] = t;
                    std::cout << "Train added successfully.\n";
                    break;
                }
                case 2: {
                    // Вывод всех поездов
                    if (count == 0) {
                        std::cout << "No trains available.\n";
                    } else {
                        for (int i = 0; i < count; ++i) {
                            std::cout << "\n--- Train " << i + 1 << " ---\n";
                            std::cout << trains[i] << "\n";
                        }
                    }
                    break;
                }
                case 3: {
                    // Поиск поезда по номеру (Day 2)
                    std::cout << "Search by number... (to be implemented in Day 2)\n";
                    break;
                }
                case 4: {
                    // Сортировка (Day 2)
                    std::cout << "Sorting... (to be implemented in Day 2)\n";
                    break;
                }
                case 5: {
                    // Удаление (Day 2)
                    std::cout << "Removing... (to be implemented in Day 2)\n";
                    break;
                }
                case 6: {
                    // Обработка текста (Day 3)
                    std::cout << "Text processing... (to be implemented in Day 3)\n";
                    break;
                }
                case 0:
                    std::cout << "Exiting program...\n";
                    break;
                default:
                    std::cout << "Invalid choice. Try again.\n";
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "Exception caught: " << e.what() << std::endl;
        }
    } while (choice != 0);

    delete[] trains;
    return 0;
}