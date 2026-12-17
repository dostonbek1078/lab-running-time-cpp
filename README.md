# Lab: Measuring and Analyzing the Running Time of Algorithms in C++

**Dostonbek Xo'jamnazarov**, Friday group, Week 3, Lab instructor: Xojiakbar Kamolov
New Uzbekistan University, Analysis of Algorithms

**Report:** [report.md](report.md) (also [report.docx](report.docx)) has all timing tables, charts, reflection answers and the Set 2 discussion.

## Files

| Exercise | Source | What is measured | Big-O |
|---|---|---|---|
| Ex 1 | [set1/ex1_array_sum.cpp](set1/ex1_array_sum.cpp) | array sum | O(n) |
| Ex 2 | [set1/ex2_linear_search.cpp](set1/ex2_linear_search.cpp) | linear search: best / average / worst | O(1) / O(n) / O(n) |
| Ex 3 | [set1/ex3_bubble_sort.cpp](set1/ex3_bubble_sort.cpp) | bubble sort vs array sum, same data | O(n²) vs O(n) |
| Ex 4 | [set1/ex4_static_vs_dynamic.cpp](set1/ex4_static_vs_dynamic.cpp) | static vs `new[]` array fill | O(n) |
| Ex 5 | [set1/ex5_vector_reserve.cpp](set1/ex5_vector_reserve.cpp) | `push_back` vs `reserve` + capacity growth | amortized O(1) per push |
| Ch 1 | [set2/ch1_bubble_vs_stdsort.cpp](set2/ch1_bubble_vs_stdsort.cpp) | bubble sort vs `std::sort` | O(n²) vs O(n log n) |
| Ch 2 | [set2/ch2_matrix_mult.cpp](set2/ch2_matrix_mult.cpp) | n×n matrix multiplication | O(n³) time, O(n²) space |
| Ch 3 | [set2/ch3_fibonacci.cpp](set2/ch3_fibonacci.cpp) | recursive vs iterative Fibonacci | O(φⁿ) vs O(n) |
| Ch 4 | [set2/ch4_vector_array_list.cpp](set2/ch4_vector_array_list.cpp) | vector vs array vs linked list | insert / search / memory |

Other files: `results/` (CSV data and raw program output), `charts/` (PNG charts), `plot.py` (draws the charts), `make_report.py` (builds the report from the CSVs).

## How to compile and run

Every program compiles cleanly with optimisations off:

```bash
g++ -O0 -std=c++17 -Wall -Wextra set1/ex1_array_sum.cpp -o ex1 && ./ex1
```

Run everything from the repository root (bubble sort at n = 100,000 makes the full run take about 5–10 minutes):

```bash
bash run_all.sh          # Linux / macOS
run_all.bat              # Windows (MinGW g++ in PATH)
python3 plot.py          # charts/*.png  (needs matplotlib)
python3 make_report.py   # report.md (+ report.docx if pandoc is installed)
```

## Methodology

- Timer: `std::chrono::high_resolution_clock` with `duration_cast<microseconds>`, the lab's template.
- Only the algorithm is inside the timed region. Filling, copying and printing are outside it.
- Each measurement is repeated 5 times and averaged. Data comes from `rand()` with `srand(42)`.
- All `new` / `new[]` allocations are released with `delete` / `delete[]`.
- The results in `results/` come from running `run_all.bat` on my own Windows 11 PC with
  g++ 16.2.0 (MinGW-W64, WinLibs). Charts and the report were rebuilt from those CSV files.
  On Windows `RAND_MAX` is 32,767, so random values repeat in large arrays (see Exercise 2 in the report).

## AI use

This lab was prepared with help from an AI assistant (Claude): it helped write the code, the scripts
and the report text. I ran all programs on my own computer, and every number in the report comes
from those runs. I have read and understood all of the code.
