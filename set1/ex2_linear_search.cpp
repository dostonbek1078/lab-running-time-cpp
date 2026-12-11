// Exercise 2 - Linear Search: Best, Average and Worst Case
// Timed:    each linearSearch call separately (best / average / worst).
// Expected: best O(1), average O(n) (~n/2 steps), worst O(n) (n steps).
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ex2_linear_search.cpp -o ex2

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;
using namespace std::chrono;

const int RUNS = 5;

int linearSearch(int A[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (A[i] == key) return i;
    }
    return -1;
}

// Times linearSearch(A, n, key) RUNS times and returns the average in microseconds.
double timeSearch(int A[], int n, int key, int& foundIndex) {
    long long total = 0;
    for (int r = 0; r < RUNS; r++) {
        auto start = high_resolution_clock::now();
        int idx = linearSearch(A, n, key);
        auto stop = high_resolution_clock::now();
        foundIndex = idx;
        total += duration_cast<microseconds>(stop - start).count();
    }
    return (double)total / RUNS;
}

int main() {
    srand(42);
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};

    ofstream csv("results/ex2.csv");
    csv << "n,best_us,avg_us,worst_us,best_idx,avg_idx,worst_idx\n";

    cout << "Exercise 2 - Linear search (average of " << RUNS << " runs, microseconds)\n";
    cout << setw(8) << "n" << setw(10) << "best" << setw(10) << "avg" << setw(10) << "worst"
         << "   found index (best/avg/worst)\n";

    for (int n : sizes) {
        int* A = new int[n];
        for (int i = 0; i < n; i++) A[i] = rand();  // untimed fill (values are >= 0)

        int iBest, iAvg, iWorst;
        double best = timeSearch(A, n, A[0], iBest);          // key is first element
        double avg = timeSearch(A, n, A[n / 2], iAvg);        // key near the middle
        double worst = timeSearch(A, n, -999999, iWorst);     // key not present

        cout << fixed << setprecision(1) << setw(8) << n << setw(10) << best << setw(10) << avg
             << setw(10) << worst << "   " << iBest << " / " << iAvg << " / " << iWorst << "\n";
        csv << n << "," << fixed << setprecision(1) << best << "," << avg << "," << worst << ","
            << iBest << "," << iAvg << "," << iWorst << "\n";

        delete[] A;
    }
    return 0;
}
