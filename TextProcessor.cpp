#include "TextProcessor.h"
#include "Exceptions.h"
#include <fstream>
#include <sstream>

namespace {

// ---- Работа с байтами в кодировке Windows-1251 ----
bool isSpaceByte(unsigned char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v' || c == 0xA0;
}

// буквы (латиница и кириллица 1251, включая Ё/ё) и цифры
bool isWordByte(unsigned char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           c >= 0xC0 || c == 0xA8 || c == 0xB8;
}

unsigned char toLowerByte(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return static_cast<unsigned char>(c + 32);
    if (c >= 0xC0 && c <= 0xDF) return static_cast<unsigned char>(c + 32);
    if (c == 0xA8) return 0xB8;
    return c;
}

// конец предложения: . ! ? и многоточие (0x85)
bool isTerminator(unsigned char c) {
    return c == '.' || c == '!' || c == '?' || c == 0x85;
}

// закрывающие кавычки и скобка, которые остаются в предложении после знака конца
bool isClosing(unsigned char c) {
    return c == '"' || c == '\'' || c == ')' || c == 0xBB || c == 0x94 || c == 0x92;
}

// ---- Перекодировка UTF-8 -> Windows-1251 ----
bool isValidUtf8(const std::string& s, bool& hasMultibyte) {
    hasMultibyte = false;
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) { ++i; continue; }
        size_t len;
        if ((c & 0xE0) == 0xC0) len = 2;
        else if ((c & 0xF0) == 0xE0) len = 3;
        else if ((c & 0xF8) == 0xF0) len = 4;
        else return false;
        if (i + len > s.size()) return false;
        for (size_t k = 1; k < len; ++k)
            if ((static_cast<unsigned char>(s[i + k]) & 0xC0) != 0x80) return false;
        hasMultibyte = true;
        i += len;
    }
    return true;
}

char unicodeToCp1251(unsigned int cp) {
    if (cp >= 0x0410 && cp <= 0x044F) return static_cast<char>(static_cast<unsigned char>(cp - 0x0410 + 0xC0));
    unsigned char r = '?';
    switch (cp) {
    case 0x0401: r = 0xA8; break;   // Ё
    case 0x0451: r = 0xB8; break;   // ё
    case 0x2013: r = 0x96; break;   // –
    case 0x2014: r = 0x97; break;   // —
    case 0x2018: r = 0x91; break;
    case 0x2019: r = 0x92; break;
    case 0x201C: r = 0x93; break;
    case 0x201D: r = 0x94; break;
    case 0x201E: r = 0x84; break;
    case 0x2026: r = 0x85; break;   // …
    case 0x00AB: r = 0xAB; break;   // «
    case 0x00BB: r = 0xBB; break;   // »
    case 0x00A0: r = ' ';  break;
    case 0x2116: r = 0xB9; break;   // №
    default: break;
    }
    return static_cast<char>(r);
}

std::string utf8ToCp1251(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) { out += static_cast<char>(c); ++i; continue; }
        size_t len = ((c & 0xE0) == 0xC0) ? 2 : ((c & 0xF0) == 0xE0) ? 3 : 4;
        unsigned int cp = (len == 2) ? (c & 0x1F) : (len == 3) ? (c & 0x0F) : (c & 0x07);
        for (size_t k = 1; k < len; ++k)
            cp = (cp << 6) | (static_cast<unsigned char>(s[i + k]) & 0x3F);
        out += unicodeToCp1251(cp);
        i += len;
    }
    return out;
}

// Приведение содержимого файла к внутренней кодировке (1251)
std::string toInternalEncoding(const std::string& raw, const std::string& fileName) {
    if (raw.size() >= 2) {
        unsigned char a = static_cast<unsigned char>(raw[0]);
        unsigned char b = static_cast<unsigned char>(raw[1]);
        if ((a == 0xFF && b == 0xFE) || (a == 0xFE && b == 0xFF))
            throw FileException(fileName, "кодировка UTF-16 не поддерживается, сохраните файл в UTF-8 или ANSI");
    }
    std::string data = raw;
    bool hadBom = false;
    if (data.size() >= 3 && static_cast<unsigned char>(data[0]) == 0xEF &&
        static_cast<unsigned char>(data[1]) == 0xBB && static_cast<unsigned char>(data[2]) == 0xBF) {
        data = data.substr(3);
        hadBom = true;
    }
    bool multibyte = false;
    if (isValidUtf8(data, multibyte) && (multibyte || hadBom)) return utf8ToCp1251(data);
    return data;   // ASCII или уже Windows-1251
}

// ---- Разбор текста на предложения и слова ----

// Слово без знаков препинания по краям, в нижнем регистре
std::string normalizeWord(const std::string& token) {
    size_t b = 0, e = token.size();
    while (b < e && !isWordByte(static_cast<unsigned char>(token[b]))) ++b;
    while (e > b && !isWordByte(static_cast<unsigned char>(token[e - 1]))) --e;
    std::string w;
    for (size_t i = b; i < e; ++i)
        w += static_cast<char>(toLowerByte(static_cast<unsigned char>(token[i])));
    return w;
}

// Извлекает следующее предложение, начиная с позиции pos. Переводы строк и повторные
// пробелы заменяются одним пробелом. Возвращает false, когда текст закончился.
bool nextSentence(const std::string& text, size_t& pos, std::string& sentence) {
    size_t n = text.size();
    while (pos < n && isSpaceByte(static_cast<unsigned char>(text[pos]))) ++pos;
    if (pos >= n) return false;
    sentence.clear();
    while (pos < n) {
        unsigned char c = static_cast<unsigned char>(text[pos]);
        if (isSpaceByte(c)) {
            if (!sentence.empty() && sentence[sentence.size() - 1] != ' ') sentence += ' ';
            ++pos;
            continue;
        }
        sentence += static_cast<char>(c);
        ++pos;
        if (isTerminator(c)) {
            while (pos < n && (isTerminator(static_cast<unsigned char>(text[pos])) ||
                               isClosing(static_cast<unsigned char>(text[pos])))) {
                sentence += text[pos];
                ++pos;
            }
            // точка внутри "3.14" или "А.С." не заканчивает предложение
            if (pos >= n || isSpaceByte(static_cast<unsigned char>(text[pos]))) break;
        }
    }
    while (!sentence.empty() && sentence[sentence.size() - 1] == ' ')
        sentence.erase(sentence.size() - 1);
    return true;
}

// Проверка наличия слова в предложении: слова выделяются строковым потоком
bool sentenceContainsWord(const std::string& sentence, const std::string& word) {
    std::istringstream words(sentence);
    std::string token;
    while (words >> token)
        if (normalizeWord(token) == word) return true;
    return false;
}

}  // namespace

TextProcessor::TextProcessor() : fileName(), text() {
    std::cout << "[TextProcessor] Конструктор по умолчанию\n";
}

TextProcessor::TextProcessor(const std::string& file) : fileName(), text() {
    loadFromFile(file);
    std::cout << "[TextProcessor] Конструктор с параметрами (файл " << fileName << ")\n";
}

TextProcessor::TextProcessor(const TextProcessor& other) : fileName(other.fileName), text(other.text) {
    std::cout << "[TextProcessor] Конструктор копирования\n";
}

TextProcessor::~TextProcessor() {
    std::cout << "[TextProcessor] Деструктор\n";
}

TextProcessor& TextProcessor::operator=(const TextProcessor& other) {
    if (this != &other) {
        fileName = other.fileName;
        text = other.text;
    }
    return *this;
}

const std::string& TextProcessor::getFileName() const { return fileName; }
const std::string& TextProcessor::getText() const { return text; }

void TextProcessor::setText(const std::string& value) {
    if (value.empty()) throw InputException("текст не может быть пустым");
    text = value;
}

bool TextProcessor::isLoaded() const { return !text.empty(); }

void TextProcessor::loadFromFile(const std::string& name) {
    std::ifstream file(name.c_str(), std::ios::in | std::ios::binary);
    if (!file.is_open()) throw FileException(name, "файл не найден или не открывается");
    std::ostringstream buffer;
    buffer << file.rdbuf();
    if (file.bad()) throw FileException(name, "ошибка при чтении файла");
    std::string converted = toInternalEncoding(buffer.str(), name);
    bool hasContent = false;
    for (size_t i = 0; i < converted.size(); ++i)
        if (!isSpaceByte(static_cast<unsigned char>(converted[i]))) { hasContent = true; break; }
    if (!hasContent) throw FileException(name, "файл пуст");
    text = converted;
    fileName = name;
}

int TextProcessor::printSentencesWithWord(const std::string& word, std::ostream& out,
                                          int* totalSentences) const {
    if (!isLoaded()) throw InputException("текст не загружен, сначала загрузите файл");
    std::string target = normalizeWord(word);
    if (target.empty()) throw InputException("нужно ввести слово (буквы или цифры)");
    for (size_t i = 0; i < target.size(); ++i)
        if (isSpaceByte(static_cast<unsigned char>(target[i])))
            throw InputException("нужно ввести одно слово без пробелов");

    int total = 0, found = 0;
    size_t pos = 0;
    std::string sentence;
    while (nextSentence(text, pos, sentence)) {
        ++total;
        if (sentenceContainsWord(sentence, target)) {
            ++found;
            out << found << ") " << sentence << '\n';
        }
    }
    if (totalSentences) *totalSentences = total;
    return found;
}

void TextProcessor::writeToFile(const std::string& name, const std::string& content) {
    std::ofstream out(name.c_str());
    if (!out.is_open()) throw FileException(name, "не удалось открыть файл для записи");
    out << content;
    out.flush();
    if (!out) throw FileException(name, "ошибка при записи в файл");
}

std::ostream& operator<<(std::ostream& out, const TextProcessor& t) {
    if (!t.isLoaded()) return out << "Текст не загружен.";
    return out << "Файл: " << t.getFileName() << ", размер текста: " << t.getText().size() << " символов";
}
