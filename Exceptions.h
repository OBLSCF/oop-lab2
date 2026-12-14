#pragma once
#include <exception>
#include <string>

// Базовое исключение программы: хранит текст, поясняющий ошибку
class LabException : public std::exception {
protected:
    std::string message;
public:
    explicit LabException(const std::string& text);
    const char* what() const noexcept override;
};

// Неверный ввод или недопустимое значение
class InputException : public LabException {
public:
    explicit InputException(const std::string& text);
};

// Обращение к несуществующему элементу (студенту, оценке)
class IndexException : public LabException {
public:
    IndexException(const std::string& what, int index, int count);
};

// Ошибки работы с файлом
class FileException : public LabException {
public:
    FileException(const std::string& fileName, const std::string& reason);
};
