#include <iostream>
#include <sstream>
#include <string>
#include "Student.h"
#include "StudentList.h"
#include "TextProcessor.h"
#include "Utils.h"
#include "Exceptions.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

// ---------- Работа со студентами ----------

static int chooseStudent(const StudentList& list, const char* prompt) {
    if (list.getCount() == 0) throw InputException("список студентов пуст");
    list.showAll(cout);
    return readInt(cin, prompt, 1, list.getCount()) - 1;
}

// Создание студента: либо конструктор по умолчанию + оператор >>, либо конструктор с параметрами
static Student* createStudent() {
    cout << "Способ создания:\n 1 - конструктор по умолчанию и ввод полей (оператор >>)\n"
            " 2 - конструктор с параметрами\n";
    int mode = readInt(cin, "Выбор: ", 1, 2);
    if (mode == 1) {
        Student* s = new Student();
        try {
            cin >> *s;
        } catch (...) {
            delete s;
            throw;
        }
        return s;
    }
    string surname = readLine(cin, "Фамилия и инициалы: ");
    int group = readInt(cin, "Номер группы (1-999999): ", 1, MAX_GROUP);
    int count = 0;
    int* grades = readGrades(cin, true, count);
    Student* s = nullptr;
    try {
        s = new Student(surname, group, grades, count);
    } catch (...) {
        delete[] grades;
        throw;
    }
    delete[] grades;
    return s;
}

static void insertStudent(StudentList& list, int position) {
    Student* s = createStudent();
    try {
        list.insert(position, s);
    } catch (...) {
        delete s;
        throw;
    }
    cout << "Студент добавлен на позицию " << position + 1 << ".\n";
}

static void editStudent(Student& s) {
    cout << "Что изменить?\n 1 - Фамилия и инициалы\n 2 - Номер группы\n 3 - Заменить все оценки\n"
            " 4 - Изменить одну оценку\n 5 - Добавить оценку\n 6 - Удалить оценку\n 0 - Отмена\n";
    int c = readInt(cin, "Выбор: ", 0, 6);
    if (c == 0) return;
    switch (c) {
    case 1:
        s.setSurname(readLine(cin, "Новые фамилия и инициалы: "));
        break;
    case 2:
        s.setGroupNumber(readInt(cin, "Новый номер группы (1-999999): ", 1, MAX_GROUP));
        break;
    case 3: {
        int count = 0;
        int* grades = readGrades(cin, true, count);
        try {
            s.setGrades(grades, count);
        } catch (...) {
            delete[] grades;
            throw;
        }
        delete[] grades;
        break;
    }
    case 4: {
        if (s.getGradesCount() == 0) throw InputException("у студента нет оценок");
        int i = readInt(cin, "Номер изменяемой оценки: ", 1, s.getGradesCount()) - 1;
        s.setGrade(i, readInt(cin, "Новое значение (2-5): ", MIN_GRADE, MAX_GRADE));
        break;
    }
    case 5:
        s.addGrade(readInt(cin, "Новая оценка (2-5): ", MIN_GRADE, MAX_GRADE));
        break;
    case 6: {
        if (s.getGradesCount() == 0) throw InputException("у студента нет оценок");
        int i = readInt(cin, "Номер удаляемой оценки: ", 1, s.getGradesCount()) - 1;
        s.removeGrade(i);
        break;
    }
    }
    cout << "Текущие данные: " << s << '\n';
}

static void studentMenu(StudentList& list) {
    while (true) {
        cout << "\n----- СТУДЕНТЫ (в списке: " << list.getCount() << ") -----\n"
                " 1 - Добавить студента в конец списка\n"
                " 2 - Добавить студента на выбранную позицию\n"
                " 3 - Редактировать студента\n"
                " 4 - Удалить студента\n"
                " 5 - Скопировать студента (конструктор копирования)\n"
                " 6 - Показать всех студентов\n"
                " 7 - Упорядочить по возрастанию среднего балла\n"
                " 8 - Показать фамилии и группы студентов, имеющих оценки 4 и 5\n"
                " 9 - Скопировать весь список (конструктор копирования списка)\n"
                " 0 - Назад\n";
        try {
            int choice = readInt(cin, "Выбор: ", 0, 9);
            switch (choice) {
            case 1:
                insertStudent(list, list.getCount());
                break;
            case 2: {
                int pos = readInt(cin, ("Позиция вставки (1-" + to_string(list.getCount() + 1) + "): ").c_str(),
                                  1, list.getCount() + 1) - 1;
                insertStudent(list, pos);
                break;
            }
            case 3: {
                int idx = chooseStudent(list, "Номер редактируемого студента: ");
                editStudent(list[idx]);
                break;
            }
            case 4: {
                int idx = chooseStudent(list, "Номер удаляемого студента: ");
                list.remove(idx);
                cout << "Студент удалён.\n";
                break;
            }
            case 5: {
                int idx = chooseStudent(list, "Номер копируемого студента: ");
                Student* copy = new Student(list[idx]);
                try {
                    list.add(copy);
                } catch (...) {
                    delete copy;
                    throw;
                }
                cout << "Копия добавлена в конец списка.\n";
                break;
            }
            case 6:
                cout << list;
                break;
            case 7:
                list.sortByAverage();
                cout << "Список упорядочен по возрастанию среднего балла:\n" << list;
                break;
            case 8:
                if (list.countGoodStudents() == 0) {
                    cout << "Студентов, имеющих оценки 4 и 5 (без оценок 2 и 3), нет.\n";
                } else {
                    cout << "Студенты, имеющие оценки 4 и 5:\n";
                    list.printGoodStudents(cout);
                }
                break;
            case 9: {
                StudentList copy(list);
                cout << "Копия списка (студентов: " << copy.getCount() << "):\n" << copy;
                cout << "Копия будет удалена при выходе из этого пункта меню.\n";
                break;
            }
            case 0:
                return;
            }
        } catch (const LabException& e) {
            cout << "\n" << e.what() << '\n';
            if (cin.eof()) return;
        } catch (const bad_alloc&) {
            cout << "\nОшибка: не хватает памяти\n";
        }
    }
}

// ---------- Работа с текстом ----------

static void createTextFile() {
    string name = readLine(cin, "Имя создаваемого файла: ");
    cout << "Вводите строки текста. Пустая строка завершает ввод.\n";
    ostringstream content;   // строковый поток накапливает введённый текст
    string line;
    while (true) {
        if (!getline(cin, line)) throw InputException("неожиданный конец ввода");
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty()) break;
        content << line << '\n';
    }
    if (content.str().empty()) throw InputException("текст не введён, файл не создан");
    TextProcessor::writeToFile(name, content.str());
    cout << "Файл " << name << " создан. Загрузите его пунктом 1.\n";
}

static void textMenu(TextProcessor& text) {
    while (true) {
        cout << "\n----- ТЕКСТ ИЗ ФАЙЛА -----\n"
                "Состояние: " << text << "\n"
                " 1 - Загрузить текст из файла\n"
                " 2 - Показать загруженный текст\n"
                " 3 - Показать предложения, содержащие заданное слово\n"
                " 4 - Создать текстовый файл (текст вводится с клавиатуры)\n"
                " 0 - Назад\n";
        try {
            int choice = readInt(cin, "Выбор: ", 0, 4);
            switch (choice) {
            case 1: {
                string name = readLine(cin, "Имя файла: ");
                text.loadFromFile(name);
                cout << "Текст загружен. " << text << '\n';
                break;
            }
            case 2:
                if (!text.isLoaded()) throw InputException("текст не загружен, сначала загрузите файл");
                cout << text.getText() << '\n';
                break;
            case 3: {
                if (!text.isLoaded()) throw InputException("текст не загружен, сначала загрузите файл");
                string word = readLine(cin, "Слово для поиска: ");
                int total = 0;
                ostringstream result;
                int found = text.printSentencesWithWord(word, result, &total);
                if (found == 0) {
                    cout << "Предложений, содержащих слово \"" << word << "\", не найдено (всего предложений: "
                         << total << ").\n";
                } else {
                    cout << "Предложения со словом \"" << word << "\":\n" << result.str()
                         << "Найдено: " << found << " из " << total << ".\n";
                }
                break;
            }
            case 4:
                createTextFile();
                break;
            case 0:
                return;
            }
        } catch (const LabException& e) {
            cout << "\n" << e.what() << '\n';
            if (cin.eof()) return;
        } catch (const bad_alloc&) {
            cout << "\nОшибка: не хватает памяти\n";
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    StudentList students;
    TextProcessor text;
    bool running = true;

    while (running) {
        cout << "\n===== ЛАБОРАТОРНАЯ РАБОТА №2 =====\n"
                " 1 - Работа со студентами (стандартные потоки)\n"
                " 2 - Работа с текстом (файловые и строковые потоки)\n"
                " 0 - Выход\n";
        try {
            int choice = readInt(cin, "Выбор: ", 0, 2);
            if (choice == 1) studentMenu(students);
            else if (choice == 2) textMenu(text);
            else running = false;
        } catch (const LabException& e) {
            cout << "\n" << e.what() << '\n';
        }
        if (cin.eof()) running = false;
    }
    cout << "Завершение работы.\n";
    return 0;
}
