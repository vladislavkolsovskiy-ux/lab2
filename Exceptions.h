#pragma once
#include <exception>
#include <string>

class InvalidInputException : public std::exception {
    std::string message;
public:
    explicit InvalidInputException(const std::string& msg);
    const char* what() const noexcept override;
};

class EmptyContainerException : public std::exception {
public:
    const char* what() const noexcept override;
};

class NotFoundException : public std::exception {
    std::string message;
public:
    explicit NotFoundException(const std::string& msg);
    const char* what() const noexcept override;
};

class FileOpenException : public std::exception {
    std::string message;
public:
    explicit FileOpenException(const std::string& fileName);
    const char* what() const noexcept override;
};
