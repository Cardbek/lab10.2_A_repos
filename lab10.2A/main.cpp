#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <limits>
#include "Student.h"

using namespace std;

int main() {
    SetConsoleCP(1251);     
    SetConsoleOutputCP(1251);
    int count = 0;
    Student* students = nullptr;
    int* indexArray = nullptr;

    int choice;
    do {
        cout << "\n=========== МЕНЮ ===========" << endl;
        cout << "1. Створити та заповнити масив студентів" << endl;
        cout << "2. Вивести таблицю (як є в пам'яті)" << endl;
        cout << "3. Фізичне сортування (Курс -> Матем -> Прізвище [DESC])" << endl;
        cout << "4. Індексне впорядкування (Курс -> Матем -> Прізвище [ASC]) та вивід" << endl;
        cout << "5. Бінарний пошук студента" << endl;
        cout << "0. Вихід" << endl;
        cout << "============================" << endl;
        cout << "Ваш вибір: ";

        while (!(cin >> choice)) {
            cout << "Помилка! Введіть число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
        case 1:
            if (students != nullptr) {
                freeMemory(students, indexArray);
                students = nullptr; indexArray = nullptr;
            }
            count = inputStudentCount();
            students = allocateMemory(count);
            fillStudentArray(students, count);
            break;
        case 2:
            if (students) printTable(students, count);
            else cout << "Масив порожній! Спочатку створіть його." << endl;
            break;
        case 3:
            if (students) {
                physicalSort(students, count);
                cout << "Масив фізично відсортовано." << endl;
                if (indexArray) { delete[] indexArray; indexArray = nullptr; }
                printTable(students, count);
            }
            else cout << "Масив порожній!" << endl;
            break;
        case 4:
            if (students) {
                if (indexArray) delete[] indexArray;
                indexArray = createIndexArray(students, count);
                indexSort(students, indexArray, count);
                printTableIndexed(students, indexArray, count);
            }
            else cout << "Масив порожній!" << endl;
            break;
        case 5:
            if (students) {
                cout << "Увага: Для коректного пошуку масив має бути фізично відсортований (пункт 3)." << endl;

                int sCourse, sMath;
                string sSurname;

                cout << "Введіть курс для пошуку: "; cin >> sCourse;
                cout << "Введіть оцінку з математики: "; cin >> sMath;
                cout << "Введіть прізвище: "; cin >> sSurname;

                int result = binarySearch(students, count, sCourse, sMath, sSurname);

                if (result != -1) {
                    cout << "\nСтудента знайдено під індексом " << result + 1 << " у таблиці!" << endl;
                    printHeader();
                    printStudentRow(students[result], result);
                    cout << "-------------------------------------------------------------------" << endl;
                }
                else {
                    cout << "\nСтудента не знайдено." << endl;
                }
            }
            else cout << "Масив порожній!" << endl;
            break;
        case 0:
            freeMemory(students, indexArray);
            cout << "Робота завершена." << endl;
            break;
        default:
            cout << "Невірний вибір." << endl;
        }

    } while (choice != 0);

    return 0;
}