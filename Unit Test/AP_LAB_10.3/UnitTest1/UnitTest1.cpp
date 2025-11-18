#include "pch.h"
#include "CppUnitTest.h"
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <iomanip>



using namespace Microsoft::VisualStudio::CppUnitTestFramework;

using namespace std;
{
    TEST_CLASS(TimeValidationTests)
    {
    public:

        TEST_METHOD(ValidTime_ShouldReturnTrue)
        {
            Assert::IsTrue(isValidTime(0, 0));
            Assert::IsTrue(isValidTime(12, 30));
            Assert::IsTrue(isValidTime(23, 59));
        }

        TEST_METHOD(InvalidTime_ShouldReturnFalse)
        {
            Assert::IsFalse(isValidTime(-1, 10));
            Assert::IsFalse(isValidTime(24, 0));
            Assert::IsFalse(isValidTime(10, -5));
            Assert::IsFalse(isValidTime(10, 60));
        }
    };

    TEST_CLASS(TimeCompareTests)
    {
    public:

        TEST_METHOD(CompareTime_Less)
        {
            Time t1{ 10, 30 };
            Time t2{ 12, 00 };
            Assert::AreEqual(-1, compareTime(t1, t2));
        }

        TEST_METHOD(CompareTime_Greater)
        {
            Time t1{ 15, 45 };
            Time t2{ 15, 10 };
            Assert::AreEqual(1, compareTime(t1, t2));
        }

        TEST_METHOD(CompareTime_Equal)
        {
            Time t1{ 8, 20 };
            Time t2{ 8, 20 };
            Assert::AreEqual(0, compareTime(t1, t2));
        }
    };

    TEST_CLASS(TimeToStringTests)
    {
    public:

        TEST_METHOD(TimeToString_CorrectFormat)
        {
            Time t{ 5, 7 };
            Assert::AreEqual(std::string("05:07"), timeToString(t));

            Time t2{ 23, 59 };
            Assert::AreEqual(std::string("23:59"), timeToString(t2));
        }
    };

    TEST_CLASS(TrainTypeStringTests)
    {
    public:

        TEST_METHOD(TrainType_ToString)
        {
            Assert::AreEqual(std::string("Звичайний"), trainTypeToString(REGULAR));
            Assert::AreEqual(std::string("Підвищ. комфорту"), trainTypeToString(COMFORT));
            Assert::AreEqual(std::string("Швидк. експрес"), trainTypeToString(EXPRESS));
        }
    };

    TEST_CLASS(SortTests)
    {
    public:

        TEST_METHOD(SortByDestination_WorksCorrectly)
        {
            Train trains[3] = {
                {"Київ", REGULAR, {10, 30}},
                {"Буча", EXPRESS, {9, 15}},
                {"Вінниця", COMFORT, {12, 00}},
            };

            sortByDestination(trains, 3);

            Assert::AreEqual(std::string("Буча"), trains[0].destination);
            Assert::AreEqual(std::string("Вінниця"), trains[1].destination);
            Assert::AreEqual(std::string("Київ"), trains[2].destination);
        }

        TEST_METHOD(SortByTime_WorksCorrectly)
        {
            Train trains[3] = {
                {"Київ", REGULAR, {15, 45}},
                {"Буча", EXPRESS, {9, 10}},
                {"Вінниця", COMFORT, {12, 00}}
            };

            sortByDepartureTime(trains, 3);

            Assert::AreEqual(9, trains[0].departureTime.hours);
            Assert::AreEqual(12, trains[1].departureTime.hours);
            Assert::AreEqual(15, trains[2].departureTime.hours);
        }
    };

}
