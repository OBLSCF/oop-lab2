#include "Student.h"
#include "Utils.h"
#include "Exceptions.h"
#include <iomanip>
#include <sstream>

Student::Student() : surname("Не указано"), groupNumber(0), grades(nullptr), gradesCount(0) {
    std::cout << "[Student] Конструктор по умолчанию\n";
}

Student::Student(const std::string& surnameValue, int group, const int* gradesValue, int count)
    : surname(), groupNumber(0), grades(nullptr), gradesCount(0) {
    setSurname(surnameValue);
    setGroupNumber(group);
    setGrades(gradesValue, count);
    std::cout << "[Student] Конструктор с параметрами (" << surname << ")\n";
}

Student::Student(const Student& other)
    : surname(other.surname), groupNumber(other.groupNumber), grades(nullptr), gradesCount(0) {
    if (other.gradesCount > 0) {
        grades = new int[other.gradesCount];
        for (int i = 0; i < other.gradesCount; ++i) grades[i] = other.grades[i];
        gradesCount = other.gradesCount;
    }
    std::cout << "[Student] Конструктор копирования (" << surname << ")\n";
}

Student::~Student() {
    std::cout << "[Student] Деструктор (" << surname << ")\n";
    delete[] grades;
}

Student& Student::operator=(const Student& other) {
    if (this != &other) {
        int* tmp = nullptr;
        if (other.gradesCount > 0) {
            tmp = new int[other.gradesCount];
            for (int i = 0; i < other.gradesCount; ++i) tmp[i] = other.grades[i];
        }
        delete[] grades;
        grades = tmp;
        gradesCount = other.gradesCount;
        surname = other.surname;
        groupNumber = other.groupNumber;
    }
    return *this;
}

const std::string& Student::getSurname() const { return surname; }
int Student::getGroupNumber() const { return groupNumber; }
int Student::getGradesCount() const { return gradesCount; }

int Student::getGrade(int index) const {
    if (index < 0 || index >= gradesCount) throw IndexException("оценки", index, gradesCount);
    return grades[index];
}

void Student::setSurname(const std::string& value) {
    if (value.empty()) throw InputException("фамилия и инициалы не могут быть пустыми");
    surname = value;
}

void Student::setGroupNumber(int value) {
    if (value < 1 || value > MAX_GROUP)
        throw InputException("номер группы должен быть в диапазоне от 1 до 999999");
    groupNumber = value;
}

void Student::setGrades(const int* values, int count) {
    if (values == nullptr || count < 1 || count > MAX_GRADES)
        throw InputException("количество оценок должно быть от 1 до 20");
    for (int i = 0; i < count; ++i)
        if (values[i] < MIN_GRADE || values[i] > MAX_GRADE)
            throw InputException("оценка должна быть от 2 до 5");
    int* tmp = new int[count];
    for (int i = 0; i < count; ++i) tmp[i] = values[i];
    delete[] grades;
    grades = tmp;
    gradesCount = count;
}

void Student::setGrade(int index, int value) {
    if (index < 0 || index >= gradesCount) throw IndexException("оценки", index, gradesCount);
    if (value < MIN_GRADE || value > MAX_GRADE) throw InputException("оценка должна быть от 2 до 5");
    grades[index] = value;
}

void Student::addGrade(int value) {
    if (value < MIN_GRADE || value > MAX_GRADE) throw InputException("оценка должна быть от 2 до 5");
    if (gradesCount >= MAX_GRADES) throw InputException("у студента уже максимальное число оценок (20)");
    int* tmp = new int[gradesCount + 1];
    for (int i = 0; i < gradesCount; ++i) tmp[i] = grades[i];
    tmp[gradesCount] = value;
    delete[] grades;
    grades = tmp;
    ++gradesCount;
}

void Student::removeGrade(int index) {
    if (index < 0 || index >= gradesCount) throw IndexException("оценки", index, gradesCount);
    if (gradesCount == 1) throw InputException("нельзя удалить единственную оценку студента");
    int* tmp = new int[gradesCount - 1];
    for (int i = 0, j = 0; i < gradesCount; ++i)
        if (i != index) tmp[j++] = grades[i];
    delete[] grades;
    grades = tmp;
    --gradesCount;
}

double Student::getAverage() const {
    if (gradesCount == 0) return 0.0;
    int sum = 0;
    for (int i = 0; i < gradesCount; ++i) sum += grades[i];
    return static_cast<double>(sum) / gradesCount;
}

bool Student::hasOnlyFoursAndFives() const {
    if (gradesCount == 0) return false;
    for (int i = 0; i < gradesCount; ++i)
        if (grades[i] < 4) return false;
    return true;
}

bool Student::operator<(const Student& other) const {
    return getAverage() < other.getAverage();
}

std::ostream& operator<<(std::ostream& out, const Student& s) {
    std::ostringstream line;   // строковый поток: форматируем строку, не меняя флаги out
    line << s.getSurname() << " | группа " << s.getGroupNumber() << " | оценки:";
    if (s.getGradesCount() == 0) line << " нет";
    for (int i = 0; i < s.getGradesCount(); ++i) line << ' ' << s.getGrade(i);
    line << " | средний балл: " << std::fixed << std::setprecision(2) << s.getAverage();
    return out << line.str();
}

std::istream& operator>>(std::istream& in, Student& s) {
    // Подсказки выводятся только при вводе с клавиатуры
    bool interactive = (&in == &std::cin);
    std::string surname = readLine(in, interactive ? "Фамилия и инициалы: " : nullptr);
    int group = readInt(in, interactive ? "Номер группы (1-999999): " : nullptr, 1, MAX_GROUP);
    int count = 0;
    int* values = readGrades(in, interactive, count);
    try {
        s.setSurname(surname);
        s.setGroupNumber(group);
        s.setGrades(values, count);
    } catch (...) {
        delete[] values;
        throw;
    }
    delete[] values;
    return in;
}
