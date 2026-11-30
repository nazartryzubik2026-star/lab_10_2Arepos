#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab10_2_A/student10_2_a.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest10_2_A
{
    TEST_CLASS(UnitTest10_2_A)
    {
    public:

        TEST_METHOD(TestSortPhysicalAndBinSearch)
        {
            const int N = 4;
            Student p[N] = {
                { "Kovalenko", 1, KN,  4, 4, 4, 4.0 },
                { "Shevchenko",  2, INF, 5, 5, 4, 14.0 / 3.0 },
                { "Bondarenko",  1, ME,  5, 5, 5, 14.0 / 3.0 },
                { "Tkachenko",   3, FI,  5, 5, 3, 13.0 / 3.0 }
            };

            SortPhysical(p, N);

            Assert::AreEqual(std::string("Bondarenko"), p[0].prizv);
            Assert::AreEqual(std::string("Shevchenko"), p[1].prizv);
            Assert::AreEqual(std::string("Tkachenko"), p[2].prizv);
            Assert::AreEqual(std::string("Kovalenko"), p[3].prizv);

            int idx = BinSearch(p, N, "Shevchenko", 14.0 / 3.0, 4);
            Assert::AreEqual(1, idx);

            int missing = BinSearch(p, N, "Absent", 5.0, 5);
            Assert::AreEqual(-1, missing);
        }

        TEST_METHOD(TestIndexSortDoesNotMutateOriginal)
        {
            const int N = 3;
            Student p[N] = {
                { "Zaharchenko", 1, KN,  3, 3, 3, 3.0 },
                { "Melnyk",      2, INF, 5, 5, 5, 5.0 },
                { "Andriienko",  1, ME,  4, 4, 4, 4.0 }
            };

            int* idx = IndexSort(p, N);
            Assert::IsNotNull(idx);

            Assert::AreEqual(1, idx[0]);
            Assert::AreEqual(2, idx[1]);
            Assert::AreEqual(0, idx[2]);

            Assert::AreEqual(std::string("Zaharchenko"), p[0].prizv);

            delete[] idx;
        }
    };
}