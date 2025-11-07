#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

void inputArray(vector<double>& arr, int i, int n) {
    if (i == n) return;
    cin >> arr[i];
    inputArray(arr, i + 1, n);
}

void printArray(const vector<double>& arr, int i, int n) {
    if (i == n) {
        cout << endl;
        return;
    }
    cout << setw(8) << fixed << setprecision(2) << arr[i] << " ";
    printArray(arr, i + 1, n);
}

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


int main() {
    int n;
    cout << "Enter n: ";
    cin >> n;

    vector<double> arr(n);
    cout << "Enter " << n << " elements:\n";
    inputArray(arr, 0, n);

    cout << "Original array:\n";
    printArray(arr, 0, n);

    double sum = sumPositive(arr, 0, n);
    int minIndex = minAbsIndex(arr, 0, n, 0);
    int maxIndex = maxAbsIndex(arr, 0, n, 0);
    if (minIndex > maxIndex) swap(minIndex, maxIndex);
    double prod = productBetween(arr, minIndex, maxIndex);

    cout << "Sum of positive elements: " << sum << endl;
    cout << "Product between min and max (by abs): " << prod << endl;

    sortOddDescending(arr, n);

    cout << "Modified array:\n";
    printArray(arr, 0, n);

    return 0;
}
