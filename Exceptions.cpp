#include "Exceptions.h"

InvalidInputException::InvalidInputException(const std::string& msg)
    : message("Ошибка ввода: " + msg) {}
const char* InvalidInputException::what() const noexcept {
    return message.c_str();
}
const char* EmptyContainerException::what() const noexcept {
    return "Список поездов пуст.";
}
NotFoundException::NotFoundException(const std::string& msg)
    : message("Не найдено: " + msg) {}
const char* NotFoundException::what() const noexcept {
    return message.c_str();
}
FileOpenException::FileOpenException(const std::string& fileName)
    : message("Не удалось открыть или прочитать файл: " + fileName) {}
const char* FileOpenException::what() const noexcept {
    return message.c_str();
}
