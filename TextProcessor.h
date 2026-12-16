#pragma once
#include <iostream>
#include <string>

// Обработка текста из файла с помощью файловых и строковых потоков.
// Внутри текст хранится в кодировке Windows-1251 (как и консоль программы);
// файлы в UTF-8 при загрузке переводятся автоматически.
class TextProcessor {
private:
    std::string fileName;
    std::string text;
public:
    TextProcessor();
    explicit TextProcessor(const std::string& file);   // создание с загрузкой файла
    TextProcessor(const TextProcessor& other);
    ~TextProcessor();
    TextProcessor& operator=(const TextProcessor& other);

    const std::string& getFileName() const;
    const std::string& getText() const;
    void setText(const std::string& value);
    bool isLoaded() const;

    void loadFromFile(const std::string& name);   // чтение файла (ifstream)

    // Печатает только предложения, содержащие слово word. Возвращает число найденных
    // предложений; в totalSentences (если не nullptr) записывается общее число предложений.
    int printSentencesWithWord(const std::string& word, std::ostream& out,
                               int* totalSentences = nullptr) const;

    static void writeToFile(const std::string& name, const std::string& content);   // запись (ofstream)
};

std::ostream& operator<<(std::ostream& out, const TextProcessor& t);
