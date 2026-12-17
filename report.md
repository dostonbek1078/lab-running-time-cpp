---
title: "Lab: Measuring and Analyzing the Running Time of Algorithms in C++"
subtitle: "Analysis of Algorithms - Week 3"
author: "Dostonbek Xo'jamnazarov - Friday group - Lab instructor: Xojiakbar Kamolov"
---
## Setup and methodology
- **Machine:** AMD Ryzen 7 5700U with Radeon Graphics (1.80 GHz, 8 GB RAM, HP 255 G8 laptop), Windows 11 (build 10.0.26300)
- **Compiler:** g++ (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0, compiled with `g++ -O0 -std=c++17 -Wall -Wextra` (optimisations off, no warnings)
- **Timer:** `std::chrono::high_resolution_clock`, `duration_cast<microseconds>`, exactly as in the lab template.
- **Repetitions:** every measurement was run 5 times; the tables show the **average**.
- **Data:** random integers from `rand()` with a fixed seed `srand(42)`, so the runs are reproducible and Exercises 1 and 3 use identical data.
- **What is timed:** only the algorithm itself. Filling arrays, making copies and printing are outside the timed region. Results are used after timing (printed or stored in a `volatile` variable) so the work cannot be optimised away.
- Times below 1 µs show as 0.0 because the timer resolution is 1 microsecond.

# Set 1 - Foundational Exercises
## Exercise 1 - Timing an Array Sum
| Input size (n) | Time (µs) | Notes |
|---|---|---|
| 1,000 | 4.0 |  |
| 5,000 | 20.0 | ×5.00 vs previous n (n ×5) |
| 10,000 | 39.4 | ×1.97 vs previous n (n ×2) |
| 50,000 | 88.0 | ×2.23 vs previous n (n ×5) |
| 100,000 | 177.6 | ×2.02 vs previous n (n ×2) |

**Reflection.** Yes. When n doubles from 5,000 to 10,000 the time grows ×1.97, and from 50,000 to 100,000 it grows ×2.02, so doubling n roughly doubles the time. Going from 1,000 to 100,000 (×100 in n) the time grows ×44. This is less than ×100 mainly because from 10,000 to 50,000 (×5 in n) the time grew only ×2.2; the most likely reason is that the CPU raised its clock speed (turbo boost) during the run, which speeds everything up by a constant factor. Every doubling step still doubles the time. The loop does a constant amount of work per element, so the running time is linear: **O(n)**.

## Exercise 2 - Linear Search: Best, Average and Worst Case
| n | Best (µs) | Avg (µs) | Worst (µs) |
|---|---|---|---|
| 1,000 | 0.0 | 1.0 | 1.8 |
| 5,000 | 0.0 | 4.0 | 9.0 |
| 10,000 | 0.0 | 9.0 | 19.0 |
| 50,000 | 0.0 | 48.6 | 96.6 |
| 100,000 | 0.0 | 58.0 | 193.6 |

**Reflection.** The **worst case** (key not present) matches the O(n) bound: it scans all n elements and its time grows from 1.8 µs to 193.6 µs as n grows ×100. The average case (key in the middle) is also linear and about half of the worst case, because it checks about n/2 elements (e.g. 48.6 vs 96.6 µs at n = 50,000). At n = 100,000 it is lower (58.0 µs) because on Windows/MinGW `RAND_MAX` is only 32,767, so values repeat in a large array: the key A[n/2] first appears at index 30,181, and the search stops there. The **best case** stays constant (below the 1 µs timer resolution for every n) because the key is found at index 0 after a single comparison, no matter how large the array is: that is O(1).

## Exercise 3 - Bubble Sort: Watching O(n²) Grow
| n | Sum time, Ex.1 (µs) | Bubble sort time (µs) | Notes |
|---|---|---|---|
| 1,000 | 1.0 | 1,553.2 | ≈ 1.6 ms |
| 5,000 | 8.0 | 39,390.8 | ≈ 39.4 ms |
| 10,000 | 17.2 | 169,024.6 | ≈ 169.0 ms |
| 50,000 | 88.0 | 5,761,384.6 | ≈ 5.76 s |
| 100,000 | 177.6 | 23,819,922.4 | ≈ 23.82 s |

![Time vs n for Exercise 1 (array sum) and Exercise 3 (bubble sort)](charts/ex1_vs_ex3.png)

**Reflection.** When n grows ×10 the bubble sort time grows ×109 (1,000 → 10,000) and ×141 (10,000 → 100,000). O(n²) predicts ×100, so the measurements match the prediction well; when n doubles (50,000 → 100,000) the time grows ×4.13, close to the predicted ×4. The larger factor at big n comes from hardware effects (the array no longer fits in the fastest cache, and the random comparisons cause branch mispredictions), not from a different growth class. On the log-log chart the bubble-sort line has slope ≈ 2 and the array-sum line has slope ≈ 1.

## Exercise 4 - Static Array vs Dynamic Array (new[])
| n | Static fill (µs) | Dynamic fill (µs) | Bytes (dynamic) |
|---|---|---|---|
| 1,000 | 1.2 | 2.0 | 4,000 |
| 5,000 | 5.4 | 10.6 | 20,000 |
| 10,000 | 10.2 | 20.6 | 40,000 |
| 50,000 | 57.2 | 113.0 | 200,000 |
| 100,000 | 114.2 | 229.0 | 400,000 |

`sizeof(A)` for the static array is always 400,000 bytes (CAP = 100,000 ints), even when only n = 1,000 elements are used.

**Reflection.** Both fills are the same O(n) loop: each grows about ×10 when n grows ×10. On my machine the dynamic fill was consistently about ×1.96–2.02 slower. This is a constant factor, not a different growth rate: with -O0 the compiler reloads the pointer `B` from the stack in every iteration before writing `B[i]`, while the address of the global array `A` is fixed, so each dynamic write costs one extra memory load. With optimisation on, this difference would disappear. The more important difference is **flexibility and memory use**. The static array's size is fixed at compile time, so it always takes 400,000 bytes and cannot hold more than 100,000 elements. The dynamic array is sized exactly to n at run time (4 × n bytes), can be as large as the heap allows, but the programmer must remember to `delete[]` it to avoid a memory leak.

## Exercise 5 - std::vector: push_back Growth vs reserve()
| n | push_back only (µs) | reserve + push_back (µs) | Capacity jumps observed |
|---|---|---|---|
| 1,000 | 36.2 | 34.0 | 11 (final capacity 1,024) |
| 5,000 | 186.8 | 170.0 | 14 (final capacity 8,192) |
| 10,000 | 411.4 | 357.8 | 15 (final capacity 16,384) |
| 50,000 | 1,463.8 | 1,348.6 | 17 (final capacity 65,536) |
| 100,000 | 2,856.0 | 2,750.8 | 18 (final capacity 131,072) |

Capacity sequence observed for n = 100,000: 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072 - it doubles every time the vector is full.

**Reflection.** Version (b) is at least as fast because `reserve(n)` allocates all the memory once, so the loop never has to reallocate and copy the elements. In version (a) every capacity jump allocates a new block twice as large and copies all existing elements into it. In our runs the difference is small (e.g. 1,463.8 vs 1,348.6 µs at n = 50,000) because most of the loop time is spent on `rand()` and the `push_back` call itself (with -O0 nothing is inlined). The doubling pattern explains *amortized O(1)*: for n elements there are only about log₂ n reallocations (18 for n = 100,000), and the total number of copied elements is 1 + 2 + 4 + … + n/2 < n. So the total work is O(n) and the average cost per push_back is constant, even though the individual calls that trigger a reallocation cost O(n).

# Set 2 - Challenge Exercises
## Challenge 1 - Bubble Sort vs std::sort
| n | Bubble sort (ms) | std::sort (ms) | Ratio (bubble / std::sort) |
|---|---|---|---|
| 1,000 | 1.928 | 0.086 | 22.4× |
| 5,000 | 37.605 | 0.392 | 95.9× |
| 10,000 | 163.618 | 0.899 | 181.9× |
| 20,000 | 775.910 | 1.815 | 427.5× |
| 50,000 | 5,807.463 | 4.977 | 1,166.9× |
| 100,000 | 23,828.316 | 10.167 | 2,343.8× |

![Bubble sort vs std::sort](charts/ch1_bubble_vs_stdsort.png)

**Reflection.** At small n both are fast (bubble sort is only 22.4× slower at n = 1,000), but the gap becomes dramatic from about n = 20,000 (~776 ms vs ~1.8 ms) and at n = 100,000 bubble sort needs 23.8 s while std::sort needs 10.2 ms: a ratio of 2,344×. The ratio keeps growing roughly like n / log n, exactly as theory predicts for O(n²) vs O(n log n). This is the same effect as the lecture example (merge sort ~40 seconds vs ~70 hours for a million items, a ratio of about 6,300×). Extrapolating our data by n² and n log n to n = 1,000,000 gives about 40 minutes for bubble sort vs about 0.12 s for std::sort, a ratio in the same order of magnitude (thousands to tens of thousands). A faster or slower computer only changes the constant, not the growth rate.

## Challenge 2 - Matrix Multiplication
| n | Multiply time (ms) | Approx. bytes used | Notes |
|---|---|---|---|
| 50 | 2.34 | 30,000 |  |
| 100 | 15.51 | 120,000 | time ×6.63, bytes ×4 |
| 200 | 138.32 | 480,000 | time ×8.92, bytes ×4 |
| 400 | 1,005.37 | 1,920,000 | time ×7.27, bytes ×4 |
| 800 | 9,531.89 | 7,680,000 | time ×9.48, bytes ×4 |

![Matrix multiplication, measured vs n³ reference](charts/ch2_matrix.png)

**Reflection.** Each time n doubles, the time grows by about ×6.6–9.5, very close to the factor 2³ = 8 predicted by **O(n³)** (three nested loops of n iterations each). Memory grows exactly ×4 each time n doubles (3n² ints: two input matrices and one result), which matches the **O(n²)** space prediction. So time grows much faster than memory: going from n = 50 to n = 800 the memory grows ×256 but the time grows ×4,073.

## Challenge 3 - Recursive vs Iterative Fibonacci
| n | Recursive time | Iterative time | Notes |
|---|---|---|---|
| 20 | 42.2 µs | 0.0 µs |  |
| 25 | 485.2 µs | 0.0 µs | recursive ×11.5 vs n − 5 |
| 30 | 4,989.2 µs | 0.0 µs | recursive ×10.3 vs n − 5 |
| 35 | 52,101.6 µs | 0.0 µs | recursive ×10.4 vs n − 5 |
| 1,000 | not run (would take years) | 1.0 µs | value overflows long long (expected); only time matters |
| 1,000,000 | not run (would take years) | 1,848.6 µs | value overflows long long (expected); only time matters |

![Recursive Fibonacci on a log scale](charts/ch3_fibonacci.png)

**Reflection.** Each +5 in n multiplies the recursive time by ×10.3–11.5, matching the predicted φ⁵ ≈ 11.1 (φ ≈ 1.618 is the golden ratio). The naive recursion recomputes the same values again and again: fib(n) calls fib(n−1) and fib(n−2), and the number of calls itself grows like the Fibonacci numbers, so the time is exponential. The iterative version computes each value only once, keeping the last two values, so it does exactly n additions: **O(n)** time and O(1) space. Even for n = 1,000,000 it needs only 1,848.6 µs, while the recursive version at n = 35 already needs 52 ms (for n ≤ 35 the iterative time is below the 1 µs timer resolution).

## Challenge 4 - Array, Vector and Linked List
**n = 100,000** (search for the value 99,998, near the end)

| Structure | Insert time (µs) | Search time (µs) | Bytes / element | Total bytes |
|---|---|---|---|---|
| vector | 948.2 | 553.6 | 5.24 | 524,288 |
| array | 185.8 | 192.6 | 4.00 | 400,000 |
| linked list | 4,098.0 | 2,234.8 | 16.00 | 1,600,000 |

**n = 1,000,000** (search for the value 999,998, near the end)

| Structure | Insert time (µs) | Search time (µs) | Bytes / element | Total bytes |
|---|---|---|---|---|
| vector | 7,761.0 | 5,380.8 | 4.19 | 4,194,304 |
| array | 1,629.6 | 1,949.0 | 4.00 | 4,000,000 |
| linked list | 37,827.0 | 15,679.6 | 16.00 | 16,000,000 |

`sizeof(Node)` = 16 bytes: 4 bytes for the int, 4 bytes of padding and 8 bytes for the pointer.

**Reflection.** The **raw array** is fastest to insert into (1,629.6 µs for 1,000,000 elements): its memory is allocated once and each insert is one write. The vector is slower (7,761.0 µs) because of the push_back call and the reallocations while it grows, and the **linked list is the slowest** (37,827.0 µs) because every element needs its own `new`, which is an expensive heap allocation. Searching is O(n) for all three. The raw array is the fastest (1,949.0 µs at n = 1,000,000) because its elements are contiguous and cache-friendly. The vector is also contiguous but was slower (5,380.8 µs) because with -O0 every `v[i]` is a real call to `operator[]` that is not inlined. The linked list is the slowest (15,679.6 µs) because it has to follow a pointer to every node, and the nodes are separate heap blocks. The **linked list uses the most memory**: 16 bytes per element instead of 4, i.e. 4× more, because each node stores an 8-byte pointer (plus padding) next to a 4-byte int (real heap use is even higher because of allocator overhead). The vector uses 4.19–5.24 bytes per element because its capacity is rounded up to a power of two. All memory is freed at the end (`delete[]` for the array, deleting every node of the list).

# Connecting Set 2 to the growth-rate chart
Our Set 2 results reproduce the lecture's growth-rate chart (1, log n, n, n log n, n², n³, 2ⁿ) from measured data. std::sort (n log n) stayed in milliseconds even at n = 100,000, while bubble sort (n²) needed 24 seconds for the same data. Matrix multiplication (n³) grew ≈8× per doubling of n, faster than any quadratic algorithm, and recursive Fibonacci (≈ 2ⁿ, more precisely φⁿ) grew ≈11× per +5 in n, so by extrapolation n = 50 would already take minutes, while the linear iterative version handled n = 1,000,000 in about 1.8 ms. Challenge 4 shows that structures with the same Big-O (O(n) search) still differ by constant factors such as memory layout and allocation cost. Overall, the growth class decides which algorithms stay practical for large n; hardware speed only shifts the curves by a constant factor.

# AI use
This lab was prepared with help from an AI assistant (Claude): it helped write the code, the scripts and the report text. I ran all programs on my own computer, and every number in this report comes from those runs (the CSV files in `results/`). I have read and understood all of the code.
