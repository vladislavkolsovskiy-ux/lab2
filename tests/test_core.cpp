#include "Train.h"
#include "TextProcessor.h"
#include "Exceptions.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>

namespace {
int passed = 0;
void check(bool value) { assert(value); ++passed; }
template<class Action> void invalid(Action action) {
    bool caught = false;
    try { action(); } catch (const InvalidInputException&) { caught = true; }
    check(caught);
}
void sentenceCase(const std::filesystem::path& path, const std::string& input,
                  int words, const std::string& expected, std::size_t count) {
    std::ofstream file(path, std::ios::binary);
    file << input;
    file.close();
    TextProcessor processor(path.u8string(), words);
    std::ostringstream result;
    check(processor.printMatchingSentences(result) == count);
    check(result.str() == expected);
}
}
int main(int argc, char** argv) {
    assert(argc == 2);
    const auto temp = std::filesystem::u8path(argv[1]);
    Train train("Москва", 12, "09:30");
    check(train.getDestination() == "Москва");
    check(train.getTrainNumber() == 12);
    Train copy(train);
    copy.setDestination("Санкт-Петербург");
    check(train.getDestination() == "Москва");
    check(copy.getDestination() == "Санкт-Петербург");
    invalid([&] { train.setTrainNumber(-1); });
    invalid([&] { train.setTrainNumber(0); });
    invalid([&] { train.setDestination(" \t"); });
    invalid([&] { train.setDepartureTime("24:00"); });
    invalid([&] { train.setDepartureTime("10:60"); });
    invalid([&] { train.setDepartureTime("9:30"); });
    check(train.getTrainNumber() == 12 && train.getDepartureTime() == "09:30");
    std::istringstream input("Нижний Новгород\n37\n23:59\n");
    input >> train;
    check(train.getDestination() == "Нижний Новгород" && train.getTrainNumber() == 37);
    std::ostringstream output;
    output << train;
    check(output.str().find("23:59") != std::string::npos);
    std::istringstream bad("Другой город\n42\n25:00\n");
    invalid([&] { bad >> train; });
    check(train.getTrainNumber() == 37 && train.getDestination() == "Нижний Новгород");
    std::istringstream badNumber("Другой город\n42abc\n12:00\n");
    invalid([&] { badNumber >> train; });

    sentenceCase(temp, "One two three. One two! One two three?", 3,
                 "One two three.\nOne two three?\n", 2);
    sentenceCase(temp, "Поезд прибыл вовремя. Ты готов? Сегодня солнечная погода!", 3,
                 "Поезд прибыл вовремя.\nСегодня солнечная погода!\n", 2);
    sentenceCase(temp, "One\n two\tthree.   A b.", 3, "One\n two\tthree.\n", 1);
    sentenceCase(temp, "One two three", 3, "One two three\n", 1);
    sentenceCase(temp, "One two three?! Next two three...", 3,
                 "One two three?!\nNext two three...\n", 2);
    sentenceCase(temp, "«Поезд прибыл вовремя!»\n\"One two three.\"", 3,
                 "«Поезд прибыл вовремя!»\n\"One two three.\"\n", 2);
    sentenceCase(temp, " \n\t", 1, "", 0);
    sentenceCase(temp, "", 1, "", 0);
    sentenceCase(temp, "One two.", 9, "", 0);
    sentenceCase(temp, "One two — three.", 3, "One two — three.\n", 1);
    sentenceCase(temp, "One , two three.", 3, "One , two three.\n", 1);
    sentenceCase(temp, "\xEF\xBB\xBFOne two three.", 3, "One two three.\n", 1);
    sentenceCase(temp, "", 1, "", 0);
    invalid([&] { TextProcessor invalidCount(temp.u8string(), 0); });
    invalid([&] { TextProcessor invalidCount(temp.u8string(), -1); });
    invalid([] { TextProcessor invalidFile("   ", 3); });
    TextProcessor defaultProcessor;
    invalid([&] { defaultProcessor.printMatchingSentences(output); });
    TextProcessor valid(temp.u8string(), 3), copied(valid);
    copied.setWordCount(2);
    check(valid.getWordCount() == 3 && copied.getWordCount() == 2);
    bool missing = false;
    try {
        TextProcessor absent(temp.u8string() + ".not-existing", 2);
        absent.printMatchingSentences(output);
    } catch (const FileOpenException&) { missing = true; }
    check(missing);
    std::filesystem::remove(temp);
    std::cout << "CORE_CHECKS_PASSED=" << passed << '\n';
}
