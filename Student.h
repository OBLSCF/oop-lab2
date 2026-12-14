#pragma once
#include <iostream>
#include <string>

// Студент: фамилия и инициалы, номер группы, успеваемость (динамический массив оценок)
class Student {
private:
    std::string surname;   // фамилия и инициалы
    int groupNumber;       // номер группы
    int* grades;           // динамический массив оценок
    int gradesCount;       // количество оценок
public:
    Student();
    Student(const std::string& surnameValue, int group, const int* gradesValue, int count);
    Student(const Student& other);
    ~Student();
    Student& operator=(const Student& other);

    // Методы доступа (get/set); set-методы проверяют значения и бросают исключения
    const std::string& getSurname() const;
    int getGroupNumber() const;
    int getGradesCount() const;
    int getGrade(int index) const;
    void setSurname(const std::string& value);
    void setGroupNumber(int value);
    void setGrades(const int* values, int count);
    void setGrade(int index, int value);
    void addGrade(int value);
    void removeGrade(int index);

    double getAverage() const;          // средний балл (0, если оценок нет)
    bool hasOnlyFoursAndFives() const;  // все оценки равны 4 или 5

    bool operator<(const Student& other) const;   // сравнение по среднему баллу
};

// Перегруженные операции вставки и извлечения
std::ostream& operator<<(std::ostream& out, const Student& s);
std::istream& operator>>(std::istream& in, Student& s);
