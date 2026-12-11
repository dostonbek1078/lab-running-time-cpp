// Challenge 1 - Bubble Sort vs std::sort: Empirical vs Theoretical
// Timed:    bubbleSort(copy1, n) and sort(copy2, copy2 + n) on IDENTICAL random data.
//           Copies are made before each run and are NOT timed.
// Expected: bubble sort O(n^2), std::sort O(n log n); the ratio grows roughly like n / log n.
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ch1_bubble_vs_stdsort.cpp -o ch1

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;
using namespace std::chrono;

const int RUNS = 5;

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
    srand(42);
    const int sizes[] = {1000, 5000, 10000, 20000, 50000, 100000};

    ofstream csv("results/ch1.csv");
    csv << "n,bubble_ms,stdsort_ms,ratio\n";

    cout << "Challenge 1 - Bubble sort vs std::sort (average of " << RUNS << " runs, ms)\n";
    cout << setw(8) << "n" << setw(14) << "bubble (ms)" << setw(16) << "std::sort (ms)" << setw(12)
         << "ratio\n";

    for (int n : sizes) {
        int* original = new int[n];
        int* copy1 = new int[n];
        int* copy2 = new int[n];
        for (int i = 0; i < n; i++) original[i] = rand();  // ONE random array

        long long bubbleTotal = 0, stdTotal = 0;  // in microseconds
        bool ok = true;
        for (int r = 0; r < RUNS; r++) {
            for (int i = 0; i < n; i++) copy1[i] = copy2[i] = original[i];  // untimed

            auto start = high_resolution_clock::now();
            bubbleSort(copy1, n);
            auto stop = high_resolution_clock::now();
            bubbleTotal += duration_cast<microseconds>(stop - start).count();

            start = high_resolution_clock::now();
            sort(copy2, copy2 + n);
            stop = high_resolution_clock::now();
            stdTotal += duration_cast<microseconds>(stop - start).count();

            ok = ok && isSorted(copy1, n) && isSorted(copy2, n);
        }

        double bubbleMs = bubbleTotal / 1000.0 / RUNS;
        double stdMs = stdTotal / 1000.0 / RUNS;
        double ratio = bubbleMs / stdMs;

        cout << fixed << setprecision(3) << setw(8) << n << setw(14) << bubbleMs << setw(16) << stdMs
             << setw(11) << setprecision(1) << ratio << "x" << (ok ? "" : "  NOT SORTED!") << "\n";
        csv << n << "," << fixed << setprecision(3) << bubbleMs << "," << stdMs << ","
            << setprecision(1) << ratio << "\n";

        delete[] original;
        delete[] copy1;
        delete[] copy2;
    }
    return 0;
}
