// Challenge 2 - Matrix Multiplication: Cubic Time and Quadratic Space
// Timed:    only the triple-nested-loop multiplication C = A x B.
//           Building the matrices (and zeroing C) is NOT timed.
// Expected: time O(n^3) (doubling n -> about 8x time), space O(n^2) (3 n^2 ints).
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ch2_matrix_mult.cpp -o ch2

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;
using namespace std::chrono;

const int RUNS = 5;
typedef vector<vector<int>> Matrix;

void multiply(const Matrix& A, const Matrix& B, Matrix& C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int sum = 0;
            for (int k = 0; k < n; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
}

int main() {
    srand(42);
    const int sizes[] = {50, 100, 200, 400, 800};

    ofstream csv("results/ch2.csv");
    csv << "n,multiply_ms,approx_bytes\n";

    cout << "Challenge 2 - Matrix multiplication (average of " << RUNS << " runs)\n";
    cout << setw(6) << "n" << setw(16) << "multiply (ms)" << setw(18) << "approx. bytes\n";

    for (int n : sizes) {
        Matrix A(n, vector<int>(n)), B(n, vector<int>(n)), C(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                A[i][j] = rand() % 10;  // small values -> no int overflow
                B[i][j] = rand() % 10;
            }

        long long total = 0;
        for (int r = 0; r < RUNS; r++) {
            auto start = high_resolution_clock::now();
            multiply(A, B, C, n);
            auto stop = high_resolution_clock::now();
            total += duration_cast<microseconds>(stop - start).count();
        }

        double ms = total / 1000.0 / RUNS;
        long long bytes = 3LL * n * n * sizeof(int);
        cout << fixed << setprecision(2) << setw(6) << n << setw(15) << ms << setw(17) << bytes
             << "   (C[0][0] = " << C[0][0] << ")\n";
        csv << n << "," << fixed << setprecision(2) << ms << "," << bytes << "\n";
    }
    return 0;
}
