#include <iostream>
#include <iomanip>
#include <limits>
#include "Student.h" 

using namespace std;

// --- Реалізація допоміжних функцій ---

string getSpecialtyString(Specialty s) {
    switch (s) {
    case COMPUTER_SCIENCE: return "Comp. Science";
    case INFORMATICS: return "Informatics";
    case MATH: return "Mathematics";
    case PHYSICS: return "Physics";
    case CYBERSECURITY: return "Cybersecurity";
    default: return "Unknown";
    }
}

void printHeader() {
    cout << "-------------------------------------------------------------------" << endl;
    cout << "| No | " << setw(15) << left << "Surname"
        << "| Crs | " << setw(15) << "Specialty"
        << "| Phys | Math | Info |" << endl;
    cout << "-------------------------------------------------------------------" << endl;
}

void printStudentRow(const Student& s, int index) {
    cout << "| " << setw(2) << index + 1 << " | "
        << setw(15) << left << s.surname
        << "|  " << s.course << "  | "
        << setw(15) << getSpecialtyString(s.specialty)
        << "|  " << setw(3) << s.gradePhysics << " |  "
        << setw(3) << s.gradeMath << " |  "
        << setw(3) << s.gradeInformatics << " |" << endl;
}

// --- Управління пам'яттю та введення ---

int inputStudentCount() {
    int n;
    do {
        cout << "Введіть кількість студентів (>0): ";
        while (!(cin >> n)) {
            cout << "Це не число! Спробуйте ще раз: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while (n <= 0);
    return n;
}

Student* allocateMemory(int count) {
    return new Student[count];
}

void freeMemory(Student* arr, int* indexArray) {
    if (arr != nullptr) {
        delete[] arr;

    }
    if (indexArray != nullptr) {
        delete[] indexArray;
    }
}

void fillStudentArray(Student* arr, int count) {
    for (int i = 0; i < count; i++) {
        cout << "\n--- Студент #" << i + 1 << " ---" << endl;

        cout << "Прізвище: ";
        cin >> arr[i].surname;

        cout << "Курс (1-6): ";
        while (!(cin >> arr[i].course) || arr[i].course < 1 || arr[i].course > 6) {
            cout << "Некоректний курс! Введіть число від 1 до 6: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Спеціальність (0-КН, 1-Інф, 2-Мат, 3-Фіз, 4-Кібер): ";
        int specInt;
        while (!(cin >> specInt) || specInt < 0 || specInt > 4) {
            cout << "Некоректний код! Введіть від 0 до 4: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        arr[i].specialty = static_cast<Specialty>(specInt);

        auto inputGrade = [](string subject) -> int {
            int g;
            cout << "Оцінка з " << subject << " (0-100): ";
            while (!(cin >> g) || g < 0 || g > 100) {
                cout << "Помилка! Оцінка має бути 0-100: ";
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            return g;
            };

        arr[i].gradePhysics = inputGrade("Фізики");
        arr[i].gradeMath = inputGrade("Математики");
        arr[i].gradeInformatics = inputGrade("Інформатики");
    }
}

// --- Вивід ---

void printTable(const Student* arr, int count) {
    printHeader();
    for (int i = 0; i < count; i++) {
        printStudentRow(arr[i], i);
    }
    cout << "-------------------------------------------------------------------" << endl;
}

void printTableIndexed(const Student* arr, int* indexArray, int count) {
    cout << "\n[ВІДОБРАЖЕННЯ ЧЕРЕЗ ІНДЕКСНИЙ МАСИВ]" << endl;
    printHeader();
    for (int i = 0; i < count; i++) {
        printStudentRow(arr[indexArray[i]], i);
    }
    cout << "-------------------------------------------------------------------" << endl;
}

// --- Сортування ---
static bool comparePhysical(const Student& a, const Student& b) {
    if (a.course != b.course) return a.course < b.course;
    if (a.gradeMath != b.gradeMath) return a.gradeMath < b.gradeMath;
    return a.surname > b.surname; // DESC
}

void physicalSort(Student* arr, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (!comparePhysical(arr[j], arr[j + 1])) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int* createIndexArray(const Student* arr, int count) {
    int* idx = new int[count];
    for (int i = 0; i < count; i++) idx[i] = i;
    return idx;
}

static bool compareIndex(const Student& a, const Student& b) {
    if (a.course != b.course) return a.course < b.course;
    if (a.gradeMath != b.gradeMath) return a.gradeMath < b.gradeMath;
    return a.surname < b.surname; // ASC
}

void indexSort(const Student* arr, int* indexArray, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (!compareIndex(arr[indexArray[j]], arr[indexArray[j + 1]])) {
                int temp = indexArray[j];
                indexArray[j] = indexArray[j + 1];
                indexArray[j + 1] = temp;
            }
        }
    }
}

// --- Пошук ---

int binarySearch(const Student* arr, int count, int searchCourse, int searchMath, string searchSurname) {
    int left = 0;
    int right = count - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Перевірка на повний збіг
        if (arr[mid].course == searchCourse &&
            arr[mid].gradeMath == searchMath &&
            arr[mid].surname == searchSurname) {
            return mid;
        }

        // Логіка порівняння повинна співпадати з comparePhysical
        bool midIsLess = false;

        if (arr[mid].course < searchCourse) midIsLess = true;
        else if (arr[mid].course > searchCourse) midIsLess = false;
        else {
            if (arr[mid].gradeMath < searchMath) midIsLess = true;
            else if (arr[mid].gradeMath > searchMath) midIsLess = false;
            else {
                if (arr[mid].surname > searchSurname) midIsLess = true;
                else midIsLess = false;
            }
        }

        if (midIsLess) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return -1;
}