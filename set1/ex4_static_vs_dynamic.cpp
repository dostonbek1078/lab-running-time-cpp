// Exercise 4 - Static Array vs Dynamic Array (new[])
// Timed:    only the fill loop of the static array and of the dynamic array, separately.
// Expected: both fills are O(n) and take about the same time; the difference is
//           flexibility (size known at compile time vs at run time), not speed.
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ex4_static_vs_dynamic.cpp -o ex4

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;
using namespace std::chrono;

const int RUNS = 5;
const int CAP = 100000;
int A[CAP];  // static array, size fixed at compile time
             // (declared outside main so its 400 KB do not sit on the stack)

int main() {
    const int sizes[] = {1000, 5000, 10000, 50000, 100000};

    ofstream csv("results/ex4.csv");
    csv << "n,static_us,dynamic_us,static_bytes,dynamic_bytes\n";

    cout << "Exercise 4 - Static vs dynamic array fill (average of " << RUNS << " runs, us)\n";
    cout << "sizeof(A) = " << sizeof(A) << " bytes (always, no matter how many elements we use)\n";
    cout << setw(8) << "n" << setw(12) << "static" << setw(12) << "dynamic" << setw(16)
         << "dynamic bytes\n";

    for (int n : sizes) {
        int* B = new int[n];  // dynamic array, sized exactly to n at run time

        long long staticTotal = 0, dynamicTotal = 0;
        for (int r = 0; r < RUNS; r++) {
            auto start = high_resolution_clock::now();
            for (int i = 0; i < n; i++) A[i] = i;  // fill static array
            auto stop = high_resolution_clock::now();
            staticTotal += duration_cast<microseconds>(stop - start).count();

            start = high_resolution_clock::now();
            for (int i = 0; i < n; i++) B[i] = i;  // fill dynamic array
            stop = high_resolution_clock::now();
            dynamicTotal += duration_cast<microseconds>(stop - start).count();
        }

        double s = (double)staticTotal / RUNS;
        double d = (double)dynamicTotal / RUNS;
        size_t dynBytes = n * sizeof(int);

        cout << fixed << setprecision(1) << setw(8) << n << setw(12) << s << setw(12) << d
             << setw(15) << dynBytes << "\n";
        csv << n << "," << fixed << setprecision(1) << s << "," << d << "," << sizeof(A) << ","
            << dynBytes << "\n";

        // use the data so the loops are not optimised away
        if (A[n - 1] != B[n - 1]) cout << "unexpected mismatch\n";

        delete[] B;  // always release dynamic memory
    }
    return 0;
}
