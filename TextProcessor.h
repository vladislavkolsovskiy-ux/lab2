#pragma once
#include <cstddef>
#include <iosfwd>
#include <string>

class TextProcessor {
    std::string fileName;
    int wordCount;
public:
    TextProcessor();
    TextProcessor(const std::string& file, int count);
    TextProcessor(const TextProcessor& other);
    TextProcessor& operator=(const TextProcessor& other);
    ~TextProcessor();

    std::string getFileName() const;
    int getWordCount() const;
    void setFileName(const std::string& file);
    void setWordCount(int count);
    std::size_t printMatchingSentences(std::ostream& output) const;
};
