#include "Utils.h"
#include "Exceptions.h"
#include <sstream>

std::string readLine(std::istream& in, const char* prompt) {
    if (prompt) std::cout << prompt;
    std::string s;
    if (!std::getline(in, s)) {
        if (in.eof()) throw InputException("неожиданный конец ввода");
        in.clear();
        throw InputException("не удалось прочитать строку");
    }
    // убираем пробелы и символ возврата каретки по краям
    size_t b = 0, e = s.size();
    while (b < e && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r')) ++b;
    while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t' || s[e - 1] == '\r')) --e;
    s = s.substr(b, e - b);
    if (s.empty()) throw InputException("значение не может быть пустым");
    return s;
}

int readInt(std::istream& in, const char* prompt, int minValue, int maxValue) {
    std::string s = readLine(in, prompt);
    size_t i = 0;
    bool negative = false;
    if (s[0] == '-' || s[0] == '+') {
        negative = (s[0] == '-');
        i = 1;
    }
    if (i == s.size() || s.size() - i > 9)
        throw InputException("\"" + s + "\" не является корректным целым числом");
    long long value = 0;
    for (; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9')
            throw InputException("\"" + s + "\" не является целым числом");
        value = value * 10 + (s[i] - '0');
    }
    if (negative) value = -value;
    if (value < minValue || value > maxValue) {
        std::ostringstream msg;
        msg << "число должно быть в диапазоне от " << minValue << " до " << maxValue;
        throw InputException(msg.str());
    }
    return static_cast<int>(value);
}

int* readGrades(std::istream& in, bool showPrompts, int& count) {
    std::ostringstream countPrompt;
    countPrompt << "Количество оценок (1-" << MAX_GRADES << "): ";
    count = readInt(in, showPrompts ? countPrompt.str().c_str() : nullptr, 1, MAX_GRADES);
    int* grades = new int[count];
    try {
        for (int i = 0; i < count; ++i) {
            std::ostringstream p;
            p << "  Оценка " << i + 1 << " (" << MIN_GRADE << "-" << MAX_GRADE << "): ";
            grades[i] = readInt(in, showPrompts ? p.str().c_str() : nullptr, MIN_GRADE, MAX_GRADE);
        }
    } catch (...) {
        delete[] grades;
        count = 0;
        throw;
    }
    return grades;
}
