#pragma once // Захист від повторного включення файлу
#include <string>

// Використовуємо std:: перед типами у .h файлі, щоб не "засмічувати" простір імен
// Але структуру та enum робимо доступними

enum Specialty {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH,
    PHYSICS,
    CYBERSECURITY
};

struct Student {
    std::string surname;
    int course;
    Specialty specialty;
    int gradePhysics;
    int gradeMath;
    int gradeInformatics;
};

// --- Прототипи функцій ---

// Допоміжні
std::string getSpecialtyString(Specialty s);
void printHeader();
void printStudentRow(const Student& s, int index);

// Управління пам'яттю та введення
int inputStudentCount();
Student* allocateMemory(int count);
void freeMemory(Student* arr, int* indexArray);
void fillStudentArray(Student* arr, int count);

// Вивід
void printTable(const Student* arr, int count);
void printTableIndexed(const Student* arr, int* indexArray, int count);

// Сортування та індексація
void physicalSort(Student* arr, int count);
int* createIndexArray(const Student* arr, int count);
void indexSort(const Student* arr, int* indexArray, int count);

// Пошук
int binarySearch(const Student* arr, int count, int searchCourse, int searchMath, std::string searchSurname);