#include "pch.h"
#include "CppUnitTest.h"
#include "../lab10.2A/Student.h" 
#include "../lab10.2A/Student.cpp" 
#include "../lab10.2A/main.cpp" 


using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestPhysicalSort)
        {
            const int count = 3;
            Student* students = new Student[count];

            students[0] = { "Andrienko", 2, COMPUTER_SCIENCE, 100, 90, 100 };

            students[1] = { "Borisov", 1, MATH, 100, 100, 100 };

            students[2] = { "Zubko", 2, PHYSICS, 100, 90, 100 };

            physicalSort(students, count);


            Assert::AreEqual(string("Borisov"), students[0].surname);
            Assert::AreEqual(1, students[0].course);

            Assert::AreEqual(string("Zubko"), students[1].surname);

            Assert::AreEqual(string("Andrienko"), students[2].surname);

            delete[] students;
        }

        TEST_METHOD(TestBinarySearch)
        {
            const int count = 3;
            Student* students = new Student[count];

            students[0] = { "Borisov", 1, MATH, 100, 100, 100 }; 
            students[1] = { "Zubko", 2, PHYSICS, 100, 90, 100 };  
            students[2] = { "Andrienko", 2, COMPUTER_SCIENCE, 100, 90, 100 };


            int foundIndex = binarySearch(students, count, 2, 90, "Zubko");
            Assert::AreEqual(1, foundIndex);

            foundIndex = binarySearch(students, count, 1, 100, "Borisov");
            Assert::AreEqual(0, foundIndex);

            int notFoundIndex = binarySearch(students, count, 5, 100, "Borisov");
            Assert::AreEqual(-1, notFoundIndex);

            notFoundIndex = binarySearch(students, count, 1, 50, "Borisov");
            Assert::AreEqual(-1, notFoundIndex);

            delete[] students;
        }

        TEST_METHOD(TestSpecialtyString)
        {
            string s1 = getSpecialtyString(COMPUTER_SCIENCE);
            Assert::AreEqual(string("Comp. Science"), s1);

            string s2 = getSpecialtyString(MATH);
            Assert::AreEqual(string("Mathematics"), s2);
        }
    };
}