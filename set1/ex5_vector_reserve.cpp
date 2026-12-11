// Exercise 5 - std::vector: push_back Growth vs reserve()
// Timed:    (a) push_back loop with no reserve, (b) reserve(n) + the same push_back loop.
//           Capacity changes are recorded in an untimed extra run so printing does not
//           distort the timings.
// Expected: both O(n) in total; push_back is amortized O(1) because capacity grows
//           geometrically (doubles with g++), so only O(log n) reallocations happen.
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ex5_vector_reserve.cpp -o ex5

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;
using namespace std::chrono;

const int RUNS = 5;

int main() {
    srand(42);
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};

    ofstream csv("results/ex5.csv");
    csv << "n,pushback_us,reserve_us,capacity_jumps,final_capacity,bytes_by_capacity\n";

    cout << "Exercise 5 - vector push_back vs reserve (average of " << RUNS << " runs, us)\n";

    for (int n : sizes) {
        // --- capacity observation run (untimed) ---
        vector<int> probe;
        size_t lastCap = probe.capacity();
        int jumps = 0;
        cout << "\nn = " << n << "  capacity jumps: ";
        for (int i = 0; i < n; i++) {
            probe.push_back(rand());
            if (probe.capacity() != lastCap) {
                lastCap = probe.capacity();
                jumps++;
                cout << lastCap << " ";
            }
        }
        cout << "\n  size: " << probe.size() << "  capacity: " << probe.capacity()
             << "  bytes (by capacity): " << probe.capacity() * sizeof(int) << "\n";

        long long pushTotal = 0, reserveTotal = 0;
        for (int r = 0; r < RUNS; r++) {
            // (a) no reservation
            auto start = high_resolution_clock::now();
            vector<int> v;
            for (int i = 0; i < n; i++) v.push_back(rand());
            auto stop = high_resolution_clock::now();
            pushTotal += duration_cast<microseconds>(stop - start).count();

            // (b) reserved ahead of time
            start = high_resolution_clock::now();
            vector<int> w;
            w.reserve(n);
            for (int i = 0; i < n; i++) w.push_back(rand());
            stop = high_resolution_clock::now();
            reserveTotal += duration_cast<microseconds>(stop - start).count();

            if (v.size() != w.size()) cout << "unexpected size mismatch\n";
        }

        double a = (double)pushTotal / RUNS;
        double b = (double)reserveTotal / RUNS;
        cout << fixed << setprecision(1) << "  push_back only: " << a << " us   reserve + push_back: "
             << b << " us\n";
        csv << n << "," << fixed << setprecision(1) << a << "," << b << "," << jumps << ","
            << probe.capacity() << "," << probe.capacity() * sizeof(int) << "\n";
    }
    return 0;
}
