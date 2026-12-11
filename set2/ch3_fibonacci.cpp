// Challenge 3 - Recursive vs Iterative Fibonacci: Exponential vs Linear
// Timed:    fibRecursive(n) for n = 20, 25, 30, 35 and fibIterative(n) for the same n
//           plus n = 1,000 and n = 1,000,000.
// Expected: recursive O(2^n) (really ~1.618^n: +5 in n -> about 11x time),
//           iterative O(n).
// Note:     F(n) for n > 92 does not fit in long long, so for n = 1,000 and 1,000,000
//           the VALUE overflows (wraps around). That is expected - we only measure time.
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ch3_fibonacci.cpp -o ch3

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;
using namespace std::chrono;

const int RUNS = 5;

long long fibRecursive(int n) {
    if (n <= 1) return n;
    return fibRecursive(n - 1) + fibRecursive(n - 2);  // exponential number of calls
}

long long fibIterative(int n) {
    // unsigned arithmetic so the expected overflow for big n is well defined
    unsigned long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        unsigned long long next = a + b;
        a = b;
        b = next;
    }
    return (long long)a;
}

int main() {
    const int sizes[] = {20, 25, 30, 35, 1000, 1000000};

    ofstream csv("results/ch3.csv");
    csv << "n,recursive_us,iterative_us,value\n";

    cout << "Challenge 3 - Fibonacci (average of " << RUNS << " runs, microseconds)\n";
    cout << setw(9) << "n" << setw(16) << "recursive" << setw(14) << "iterative" << "   F(n)\n";

    for (int n : sizes) {
        long long iterTotal = 0;
        volatile long long value = 0;
        for (int r = 0; r < RUNS; r++) {
            auto start = high_resolution_clock::now();
            long long f = fibIterative(n);
            auto stop = high_resolution_clock::now();
            value = f;
            iterTotal += duration_cast<microseconds>(stop - start).count();
        }
        double iterAvg = (double)iterTotal / RUNS;

        cout << fixed << setprecision(1) << setw(9) << n;
        csv << n << ",";
        if (n <= 35) {  // never run the naive recursion for big n
            long long recTotal = 0;
            for (int r = 0; r < RUNS; r++) {
                auto start = high_resolution_clock::now();
                long long f = fibRecursive(n);
                auto stop = high_resolution_clock::now();
                if (f != value) cout << " [mismatch!] ";
                recTotal += duration_cast<microseconds>(stop - start).count();
            }
            double recAvg = (double)recTotal / RUNS;
            cout << setw(16) << recAvg;
            csv << fixed << setprecision(1) << recAvg;
        } else {
            cout << setw(16) << "not run";
            csv << "";
        }
        cout << setw(14) << iterAvg << "   " << value << (n > 92 ? "  (overflowed)" : "") << "\n";
        csv << "," << fixed << setprecision(1) << iterAvg << "," << value << "\n";
    }
    return 0;
}
