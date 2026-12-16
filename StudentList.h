#pragma once
#include <iostream>
#include "Student.h"

// Динамический список студентов (массив указателей на Student, без контейнеров STL).
// Владеет добавленными объектами и удаляет их в деструкторе.
class StudentList {
private:
    Student** items;
    int count;
    int capacity;

    void grow();
    void swapWith(StudentList& other);
public:
    StudentList();
    explicit StudentList(int initialCapacity);
    StudentList(const StudentList& other);
    ~StudentList();
    StudentList& operator=(const StudentList& other);

    int getCount() const;
    int getCapacity() const;

    void add(Student* s);                   // в конец списка (список становится владельцем)
    void insert(int position, Student* s);  // на позицию 0..count
    void remove(int index);                 // удаление по индексу

    Student& operator[](int index);
    const Student& operator[](int index) const;
    StudentList& operator+=(Student* s);

    void sortByAverage();                          // по возрастанию среднего балла
    int countGoodStudents() const;                 // студенты только с оценками 4 и 5
    void printGoodStudents(std::ostream& out) const;
    void showAll(std::ostream& out) const;
};

std::ostream& operator<<(std::ostream& out, const StudentList& list);
