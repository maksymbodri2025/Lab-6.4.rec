#include "pch.h"
#include "CppUnitTest.h"
#include <vector>
#include <cmath>
#include <algorithm>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

double sumPositive(const vector<double>& arr, int i, int n) {
    if (i == n) return 0;
    return (arr[i] > 0 ? arr[i] : 0) + sumPositive(arr, i + 1, n);
}

int minAbsIndex(const vector<double>& arr, int i, int n, int currentMin) {
    if (i == n) return currentMin;
    if (fabs(arr[i]) < fabs(arr[currentMin]))
        currentMin = i;
    return minAbsIndex(arr, i + 1, n, currentMin);
}

int maxAbsIndex(const vector<double>& arr, int i, int n, int currentMax) {
    if (i == n) return currentMax;
    if (fabs(arr[i]) > fabs(arr[currentMax]))
        currentMax = i;
    return maxAbsIndex(arr, i + 1, n, currentMax);
}

double productBetween(const vector<double>& arr, int start, int end) {
    if (start >= end - 1) return 1;
    return arr[start + 1] * productBetween(arr, start + 1, end);
}

void collectOdds(const vector<double>& arr, int i, int n, vector<double>& odds) {
    if (i == n) return;
    if (int(arr[i]) % 2 != 0) odds.push_back(arr[i]);
    collectOdds(arr, i + 1, n, odds);
}

void placeOdds(vector<double>& arr, int i, int n, vector<double>& odds, int& k) {
    if (i == n) return;
    if (int(arr[i]) % 2 != 0) arr[i] = odds[k++];
    placeOdds(arr, i + 1, n, odds, k);
}

void sortOddDescending(vector<double>& arr, int n) {
    vector<double> odds;
    collectOdds(arr, 0, n, odds);
    sort(odds.begin(), odds.end(), greater<double>());
    int k = 0;
    placeOdds(arr, 0, n, odds, k);
}

namespace RecursiveTests
{
    TEST_CLASS(RecursiveTests)
    {
    public:

        TEST_METHOD(Test_SumPositive_Recursive)
        {
            vector<double> arr = { -1.5, 2.0, 3.0, -4.0, 1.0 };
            double result = sumPositive(arr, 0, arr.size());
            Assert::AreEqual(6.0, result, 0.001, L"Sum of positives should be 6.0");
        }
        TEST_METHOD(Test_SortOddDescending_Recursive)
        {
            vector<double> arr = { 9, 2, 3, 4, 5 };
            sortOddDescending(arr, arr.size());
            vector<double> expected = { 9, 2, 5, 4, 3 };
            for (int i = 0; i < arr.size(); i++)
                Assert::AreEqual(expected[i], arr[i], 0.001, L"Recursive odd sort failed");
        }
    };
}
