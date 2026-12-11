// Exercise 3 - Bubble Sort: Watching O(n^2) Grow
// Timed:    arraySum (Ex 1) and bubbleSort on the SAME random data as Ex 1 (seed 42).
//           Every bubble-sort run gets a fresh unsorted copy; copying is NOT timed.
// Expected: arraySum O(n), bubbleSort O(n^2).
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ex3_bubble_sort.cpp -o ex3

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;
using namespace std::chrono;

const int RUNS = 5;

int arraySum(int A[], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += A[i];
    return sum;
}

void bubbleSort(int A[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (A[j] > A[j + 1]) {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
            }
        }
    }
}

bool isSorted(int A[], int n) {
    for (int i = 1; i < n; i++)
        if (A[i - 1] > A[i]) return false;
    return true;
}

int main() {
    srand(42);  // same seed and same fill order as Ex 1 -> identical data
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};

    ofstream csv("results/ex3.csv");
    csv << "n,sum_avg_us,bubble_run1,bubble_run2,bubble_run3,bubble_run4,bubble_run5,bubble_avg_us\n";

    cout << "Exercise 3 - Sum vs Bubble sort (microseconds, average of " << RUNS << " runs)\n";

    for (int n : sizes) {
        int* original = new int[n];
        int* work = new int[n];
        for (int i = 0; i < n; i++) original[i] = rand() % 1000;  // untimed fill

        // (1) array sum, same as Ex 1
        long long sumTotal = 0;
        volatile int sink = 0;
        for (int r = 0; r < RUNS; r++) {
            auto start = high_resolution_clock::now();
            int s = arraySum(original, n);
            auto stop = high_resolution_clock::now();
            sink = s;
            sumTotal += duration_cast<microseconds>(stop - start).count();
        }
        (void)sink;

        // (2) bubble sort on a fresh copy each run
        long long bubble[RUNS];
        long long bubbleTotal = 0;
        bool ok = true;
        for (int r = 0; r < RUNS; r++) {
            for (int i = 0; i < n; i++) work[i] = original[i];  // fresh copy, untimed
            auto start = high_resolution_clock::now();
            bubbleSort(work, n);
            auto stop = high_resolution_clock::now();
            bubble[r] = duration_cast<microseconds>(stop - start).count();
            bubbleTotal += bubble[r];
            ok = ok && isSorted(work, n);
        }

        double sumAvg = (double)sumTotal / RUNS;
        double bubbleAvg = (double)bubbleTotal / RUNS;
        cout << fixed << setprecision(1) << "n = " << setw(6) << n << "   sum: " << setw(8) << sumAvg
             << " us   bubble: " << setw(12) << bubbleAvg << " us   sorted correctly: "
             << (ok ? "yes" : "NO") << "\n";

        csv << n << "," << fixed << setprecision(1) << sumAvg;
        for (int r = 0; r < RUNS; r++) csv << "," << bubble[r];
        csv << "," << bubbleAvg << "\n";

        delete[] original;
        delete[] work;
    }
    return 0;
}
