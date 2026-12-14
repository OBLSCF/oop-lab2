#pragma once
#include <iostream>
#include <string>

// Ограничения на данные студента
const int MIN_GRADE = 2;
const int MAX_GRADE = 5;
const int MAX_GRADES = 20;      // максимальное количество оценок у одного студента
const int MAX_GROUP = 999999;   // максимальный номер группы

// Чтение строки. Если prompt != nullptr, он выводится на экран.
// При чтении не с клавиатуры prompt передаётся как nullptr.
std::string readLine(std::istream& in, const char* prompt);

// Чтение целого числа из диапазона [minValue, maxValue]
int readInt(std::istream& in, const char* prompt, int minValue, int maxValue);

// Чтение количества оценок и самих оценок. Возвращает динамический массив
// (освобождать через delete[]), в count записывается количество оценок.
int* readGrades(std::istream& in, bool showPrompts, int& count);
