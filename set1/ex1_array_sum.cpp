// Exercise 1 - Timing an Array Sum (Linear Time)
// Timed:    only the call to arraySum(A, n). Filling the array is NOT timed.
// Expected: O(n) - time should grow in proportion to n.
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ex1_array_sum.cpp -o ex1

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
    for (int i = 0; i < n; i++) {
        sum += A[i];  // this loop is what we time
    }
    return sum;
}

int main() {
    srand(42);  // fixed seed -> same data every run (and same as Ex 3)
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};

    ofstream csv("results/ex1.csv");
    csv << "n,run1,run2,run3,run4,run5,avg_us\n";

    cout << "Exercise 1 - Array sum (time in microseconds)\n";
    cout << setw(8) << "n" << " | runs" << setw(30) << " | avg (us)\n";

    for (int n : sizes) {
        int* A = new int[n];
        for (int i = 0; i < n; i++) A[i] = rand() % 1000;  // untimed fill

        long long times[RUNS];
        long long total = 0;
        volatile int sink = 0;  // stops the compiler from dropping the call

        for (int r = 0; r < RUNS; r++) {
            auto start = high_resolution_clock::now();
            int s = arraySum(A, n);
            auto stop = high_resolution_clock::now();
            sink = s;
            times[r] = duration_cast<microseconds>(stop - start).count();
            total += times[r];
        }
        double avg = (double)total / RUNS;

        cout << setw(8) << n << " | ";
        csv << n;
        for (int r = 0; r < RUNS; r++) {
            cout << setw(5) << times[r] << " ";
            csv << "," << times[r];
        }
        cout << "| " << fixed << setprecision(1) << avg << "   (sum = " << sink << ")\n";
        csv << "," << fixed << setprecision(1) << avg << "\n";

        delete[] A;
    }
    return 0;
}
