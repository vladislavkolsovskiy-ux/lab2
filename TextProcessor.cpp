#include "TextProcessor.h"
#include "Exceptions.h"
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
// Слова разделяются пробельными символами. Пунктуация без букв/цифр не считается словом.
bool containsWordCharacter(const std::string& token) {
    for (std::size_t i = 0; i < token.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(token[i]);
        if (c < 128 && std::isalnum(c)) return true;
        // Русские буквы и буквы расширенной кириллицы в кодировке UTF-8.
        if ((c >= 0xD0 && c <= 0xD4) && i + 1 < token.size()) {
            const unsigned char next = static_cast<unsigned char>(token[i + 1]);
            if (next >= 0x80 && next <= 0xBF) return true;
        }
    }
    return false;
}
int countWords(const std::string& sentence) {
    std::istringstream words(sentence);
    std::string token;
    int count = 0;
    while (words >> token)
        if (containsWordCharacter(token)) ++count;
    return count;
}
bool isSentenceEnd(char c) { return c == '.' || c == '!' || c == '?'; }
std::size_t closingQuoteLength(const std::string& text, std::size_t pos) {
    if (pos >= text.size()) return 0;
    const char c = text[pos];
    if (c == '"' || c == '\'' || c == ')' || c == ']' || c == '}') return 1;
    if (text.compare(pos, 2, "»") == 0) return 2;
    if (text.compare(pos, 3, "”") == 0) return 3;
    return 0;
}
}

TextProcessor::TextProcessor() : fileName(), wordCount(1) {
    std::cout << "[Обработка текста] Конструктор без параметров.\n";
}
TextProcessor::TextProcessor(const std::string& file, int count)
    : fileName(), wordCount(1) {
    setFileName(file);
    setWordCount(count);
    std::cout << "[Текст: " << fileName << "] Конструктор с параметрами.\n";
}
TextProcessor::TextProcessor(const TextProcessor& other)
    : fileName(other.fileName), wordCount(other.wordCount) {
    std::cout << "[Текст: " << fileName << "] Конструктор копирования.\n";
}
TextProcessor& TextProcessor::operator=(const TextProcessor& other) {
    if (this != &other) {
        fileName = other.fileName;
        wordCount = other.wordCount;
    }
    return *this;
}
TextProcessor::~TextProcessor() {
    std::cout << "[Текст: " << fileName << "] Деструктор.\n";
}
std::string TextProcessor::getFileName() const { return fileName; }
int TextProcessor::getWordCount() const { return wordCount; }
void TextProcessor::setFileName(const std::string& file) {
    if (file.find_first_not_of(" \t\r\n") == std::string::npos)
        throw InvalidInputException("Имя файла не может быть пустым.");
    fileName = file;
}
void TextProcessor::setWordCount(int count) {
    if (count <= 0)
        throw InvalidInputException("Количество слов должно быть положительным.");
    wordCount = count;
}
std::size_t TextProcessor::printMatchingSentences(std::ostream& output) const {
    if (fileName.empty()) throw InvalidInputException("Сначала укажите имя файла.");
    std::ifstream file(std::filesystem::u8path(fileName));
    if (!file) throw FileOpenException(fileName);
    std::ostringstream buffer;
    buffer << file.rdbuf();
    if (file.bad()) throw FileOpenException(fileName);
    std::string text = buffer.str();
    if (text.compare(0, 3, "\xEF\xBB\xBF") == 0) text.erase(0, 3);

    std::ostringstream sentence;
    std::size_t matches = 0;
    const auto emit = [&]() {
        std::string value = sentence.str();
        const std::size_t first = value.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            value = value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
            if (countWords(value) == wordCount) {
                output << value << '\n';
                ++matches;
            }
        }
        sentence.str("");
        sentence.clear();
    };
    for (std::size_t i = 0; i < text.size(); ++i) {
        sentence << text[i];
        if (isSentenceEnd(text[i])) {
            while (i + 1 < text.size() && isSentenceEnd(text[i + 1]))
                sentence << text[++i];
            std::size_t closing = closingQuoteLength(text, i + 1);
            while (closing != 0) {
                sentence << text.substr(i + 1, closing);
                i += closing;
                closing = closingQuoteLength(text, i + 1);
            }
            emit();
        }
    }
    emit(); // Последнее предложение может заканчиваться вместе с файлом.
    return matches;
}
