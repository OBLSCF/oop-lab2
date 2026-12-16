#include "StudentList.h"
#include "Exceptions.h"

StudentList::StudentList() : items(new Student*[4]), count(0), capacity(4) {
    std::cout << "[StudentList] Конструктор по умолчанию\n";
}

StudentList::StudentList(int initialCapacity) : items(nullptr), count(0), capacity(initialCapacity) {
    if (initialCapacity < 1) throw InputException("начальная вместимость списка должна быть не меньше 1");
    items = new Student*[capacity];
    std::cout << "[StudentList] Конструктор с параметрами\n";
}

StudentList::StudentList(const StudentList& other)
    : items(new Student*[other.capacity]), count(0), capacity(other.capacity) {
    try {
        for (int i = 0; i < other.count; ++i) {
            items[i] = new Student(*other.items[i]);
            ++count;
        }
    } catch (...) {
        for (int i = 0; i < count; ++i) delete items[i];
        delete[] items;
        throw;
    }
    std::cout << "[StudentList] Конструктор копирования\n";
}

StudentList::~StudentList() {
    std::cout << "[StudentList] Деструктор\n";
    for (int i = 0; i < count; ++i) delete items[i];
    delete[] items;
}

void StudentList::swapWith(StudentList& other) {
    Student** i = items;  items = other.items;       other.items = i;
    int c = count;        count = other.count;       other.count = c;
    int cap = capacity;   capacity = other.capacity; other.capacity = cap;
}

StudentList& StudentList::operator=(const StudentList& other) {
    if (this != &other) {
        StudentList tmp(other);
        swapWith(tmp);
    }
    return *this;
}

int StudentList::getCount() const { return count; }
int StudentList::getCapacity() const { return capacity; }

void StudentList::grow() {
    int newCapacity = capacity * 2;
    Student** bigger = new Student*[newCapacity];
    for (int i = 0; i < count; ++i) bigger[i] = items[i];
    delete[] items;
    items = bigger;
    capacity = newCapacity;
}

void StudentList::add(Student* s) {
    insert(count, s);
}

void StudentList::insert(int position, Student* s) {
    if (s == nullptr) throw InputException("нельзя добавить пустой объект");
    if (position < 0 || position > count)
        throw InputException("позиция вставки должна быть от 1 до " + std::to_string(count + 1));
    if (count == capacity) grow();
    for (int i = count; i > position; --i) items[i] = items[i - 1];
    items[position] = s;
    ++count;
}

void StudentList::remove(int index) {
    if (count == 0) throw InputException("список студентов пуст, удалять нечего");
    if (index < 0 || index >= count) throw IndexException("студента", index, count);
    delete items[index];
    for (int i = index; i < count - 1; ++i) items[i] = items[i + 1];
    --count;
}

Student& StudentList::operator[](int index) {
    if (index < 0 || index >= count) throw IndexException("студента", index, count);
    return *items[index];
}

const Student& StudentList::operator[](int index) const {
    if (index < 0 || index >= count) throw IndexException("студента", index, count);
    return *items[index];
}

StudentList& StudentList::operator+=(Student* s) {
    add(s);
    return *this;
}

// Устойчивая сортировка вставками по возрастанию среднего балла
void StudentList::sortByAverage() {
    for (int i = 1; i < count; ++i) {
        Student* key = items[i];
        int j = i - 1;
        while (j >= 0 && *key < *items[j]) {
            items[j + 1] = items[j];
            --j;
        }
        items[j + 1] = key;
    }
}

int StudentList::countGoodStudents() const {
    int n = 0;
    for (int i = 0; i < count; ++i)
        if (items[i]->hasOnlyFoursAndFives()) ++n;
    return n;
}

void StudentList::printGoodStudents(std::ostream& out) const {
    for (int i = 0; i < count; ++i)
        if (items[i]->hasOnlyFoursAndFives())
            out << items[i]->getSurname() << ", группа " << items[i]->getGroupNumber() << '\n';
}

void StudentList::showAll(std::ostream& out) const {
    if (count == 0) {
        out << "Список студентов пуст.\n";
        return;
    }
    for (int i = 0; i < count; ++i) out << i + 1 << ") " << *items[i] << '\n';
}

std::ostream& operator<<(std::ostream& out, const StudentList& list) {
    list.showAll(out);
    return out;
}
