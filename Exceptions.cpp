#include "Exceptions.h"
#include <sstream>

LabException::LabException(const std::string& text) : message(text) {}

const char* LabException::what() const noexcept {
    return message.c_str();
}

InputException::InputException(const std::string& text)
    : LabException("Ошибка ввода: " + text) {}

IndexException::IndexException(const std::string& what, int index, int count)
    : LabException("") {
    std::ostringstream s;
    s << "Ошибка: " << what << " с номером " << index + 1
      << " не существует (всего: " << count << ")";
    message = s.str();
}

FileException::FileException(const std::string& fileName, const std::string& reason)
    : LabException("Ошибка файла \"" + fileName + "\": " + reason) {}
