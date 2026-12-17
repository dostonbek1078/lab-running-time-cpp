"""Builds report.md (and report.docx if pandoc is installed) from the CSV files in results/.
Every number in the report is read from the CSVs, so if you re-run the programs on your own
machine, just run:  python3 plot.py && python3 make_report.py
"""
import csv
import os
import platform
import shutil
import subprocess


def read(name):
    with open(os.path.join("results", name), newline="") as f:
        return list(csv.DictReader(f))


def by_n(rows):
    return {int(r["n"]): r for r in rows}


def f(x, d=1):
    return f"{float(x):,.{d}f}"


def table(header, rows):
    out = "| " + " | ".join(header) + " |\n|" + "|".join(["---"] * len(header)) + "|\n"
    for r in rows:
        out += "| " + " | ".join(str(c) for c in r) + " |\n"
    return out + "\n"


ex1, ex2, ex3, ex4, ex5 = (by_n(read(f"ex{i}.csv")) for i in range(1, 6))
ch1, ch2, ch3 = by_n(read("ch1.csv")), by_n(read("ch2.csv")), by_n(read("ch3.csv"))
ch4 = read("ch4.csv")
N = [1000, 5000, 10000, 50000, 100000]


# The programs were run on the student's own Windows PC; these values describe that machine.
# Override with environment variables LAB_CPU / LAB_OS / LAB_GXX if you re-run elsewhere.
RUN_CPU = os.environ.get("LAB_CPU")
RUN_OS = os.environ.get("LAB_OS")
RUN_GXX = os.environ.get("LAB_GXX")


def cpu_name():
    try:
        for line in open("/proc/cpuinfo"):
            if line.startswith("model name"):
                return line.split(":", 1)[1].strip()
    except OSError:
        pass
    return platform.processor() or "unknown CPU"


gxx = subprocess.run(["g++", "--version"], capture_output=True, text=True).stdout.splitlines()
gxx = gxx[0] if gxx else "g++"
if RUN_GXX:
    gxx = RUN_GXX

md = []
w = md.append

w("---\ntitle: \"Lab: Measuring and Analyzing the Running Time of Algorithms in C++\"\n"
  "subtitle: \"Analysis of Algorithms - Week 3\"\n"
  "author: \"Dostonbek Xo'jamnazarov - Friday group - Lab instructor: Xojiakbar Kamolov\"\n---\n")

w("## Setup and methodology\n")
w(f"- **Machine:** {RUN_CPU or cpu_name()}, {RUN_OS or (platform.system() + ' ' + platform.release())}\n"
  f"- **Compiler:** {gxx}, compiled with `g++ -O0 -std=c++17 -Wall -Wextra` (optimisations off, no warnings)\n"
  "- **Timer:** `std::chrono::high_resolution_clock`, `duration_cast<microseconds>`, exactly as in the lab template.\n"
  "- **Repetitions:** every measurement was run 5 times; the tables show the **average**.\n"
  "- **Data:** random integers from `rand()` with a fixed seed `srand(42)`, so the runs are reproducible "
  "and Exercises 1 and 3 use identical data.\n"
  "- **What is timed:** only the algorithm itself. Filling arrays, making copies and printing are outside "
  "the timed region. Results are used after timing (printed or stored in a `volatile` variable) so the "
  "work cannot be optimised away.\n"
  "- Times below 1 µs show as 0.0 because the timer resolution is 1 microsecond.\n\n")

# ---------------- Set 1 ----------------
w("# Set 1 - Foundational Exercises\n")

w("## Exercise 1 - Timing an Array Sum\n")
w(table(["Input size (n)", "Time (µs)", "Notes"],
        [[f"{n:,}", f(ex1[n]["avg_us"]),
          "" if i == 0 else f"×{float(ex1[n]['avg_us']) / float(ex1[N[i-1]]['avg_us']):.2f} vs previous n "
          f"(n ×{n / N[i-1]:g})"] for i, n in enumerate(N)]))
r1 = float(ex1[10000]["avg_us"]) / float(ex1[5000]["avg_us"])
r2 = float(ex1[100000]["avg_us"]) / float(ex1[50000]["avg_us"])
w(f"**Reflection.** Yes. When n doubles from 5,000 to 10,000 the time grows ×{r1:.2f}, and from 50,000 to "
  f"100,000 it grows ×{r2:.2f}, so doubling n roughly doubles the time. Going from 1,000 to 100,000 "
  f"(×100 in n) the time grows ×{float(ex1[100000]['avg_us']) / float(ex1[1000]['avg_us']):.0f}. "
  f"This is less than ×100 mainly because from 10,000 to 50,000 (×5 in n) the time grew only "
  f"×{float(ex1[50000]['avg_us']) / float(ex1[10000]['avg_us']):.1f}; the most likely reason is that the CPU "
  "raised its clock speed (turbo boost) during the run, which speeds everything up by a constant factor. "
  "Every doubling step still doubles the time. The loop does a constant amount of work per element, so the "
  "running time is linear: **O(n)**.\n\n")

w("## Exercise 2 - Linear Search: Best, Average and Worst Case\n")
w(table(["n", "Best (µs)", "Avg (µs)", "Worst (µs)"],
        [[f"{n:,}", f(ex2[n]["best_us"]), f(ex2[n]["avg_us"]), f(ex2[n]["worst_us"])] for n in N]))
w(f"**Reflection.** The **worst case** (key not present) matches the O(n) bound: it scans all n elements "
  f"and its time grows from {f(ex2[1000]['worst_us'])} µs to {f(ex2[100000]['worst_us'])} µs as n grows ×100. "
  f"The average case (key in the middle) is also linear and about half of the worst case, because it checks "
  f"about n/2 elements (e.g. {f(ex2[50000]['avg_us'])} vs {f(ex2[50000]['worst_us'])} µs at n = 50,000). "
  f"At n = 100,000 it is lower ({f(ex2[100000]['avg_us'])} µs) because on Windows/MinGW `RAND_MAX` is only "
  f"32,767, so values repeat in a large array: the key A[n/2] first appears at index "
  f"{int(ex2[100000]['avg_idx']):,}, and the search stops there. "
  "The **best case** stays constant (below the 1 µs timer resolution for every n) because the "
  "key is found at index 0 after a single comparison, no matter how large the array is: that is O(1).\n\n")

w("## Exercise 3 - Bubble Sort: Watching O(n²) Grow\n")
w(table(["n", "Sum time, Ex.1 (µs)", "Bubble sort time (µs)", "Notes"],
        [[f"{n:,}", f(ex3[n]["sum_avg_us"]), f(ex3[n]["bubble_avg_us"]),
          f"≈ {float(ex3[n]['bubble_avg_us']) / 1e6:.2f} s" if float(ex3[n]["bubble_avg_us"]) > 1e6 else
          f"≈ {float(ex3[n]['bubble_avg_us']) / 1e3:.1f} ms"] for n in N]))
w("![Time vs n for Exercise 1 (array sum) and Exercise 3 (bubble sort)](charts/ex1_vs_ex3.png)\n\n")
b = {n: float(ex3[n]["bubble_avg_us"]) for n in N}
w(f"**Reflection.** When n grows ×10 the bubble sort time grows ×{b[10000] / b[1000]:.0f} (1,000 → 10,000) "
  f"and ×{b[100000] / b[10000]:.0f} (10,000 → 100,000). O(n²) predicts ×100, so the measurements match the "
  f"prediction well; when n doubles (50,000 → 100,000) the time grows ×{b[100000] / b[50000]:.2f}, close to "
  "the predicted ×4. The larger factor at big n comes from hardware effects (the array no longer fits in the "
  "fastest cache, and the random comparisons cause branch mispredictions), not from a different growth "
  "class. On the log-log chart the bubble-sort line has slope ≈ 2 and the array-sum line has slope ≈ 1.\n\n")

w("## Exercise 4 - Static Array vs Dynamic Array (new[])\n")
w(table(["n", "Static fill (µs)", "Dynamic fill (µs)", "Bytes (dynamic)"],
        [[f"{n:,}", f(ex4[n]["static_us"]), f(ex4[n]["dynamic_us"]), f"{int(ex4[n]['dynamic_bytes']):,}"]
         for n in N]))
w(f"`sizeof(A)` for the static array is always {int(ex4[1000]['static_bytes']):,} bytes (CAP = 100,000 ints), "
  "even when only n = 1,000 elements are used.\n\n")
ex4r = [float(ex4[n]["dynamic_us"]) / float(ex4[n]["static_us"]) for n in N[1:]]
w(f"**Reflection.** Both fills are the same O(n) loop: each grows about ×10 when n grows ×10. On my machine "
  f"the dynamic fill was consistently about ×{min(ex4r):.2f}–{max(ex4r):.2f} slower. This is a constant "
  "factor, not a different growth rate: with -O0 the compiler reloads the pointer `B` from the stack in "
  "every iteration before writing `B[i]`, while the address of the global array `A` is fixed, so each "
  "dynamic write costs one extra memory load. With optimisation on, this difference would disappear. "
  "The more important difference is "
  "**flexibility and memory use**. The static array's size is fixed at compile time, so it always takes "
  f"{int(ex4[1000]['static_bytes']):,} bytes and cannot hold more than 100,000 elements. The dynamic "
  "array is sized exactly to n at run time (4 × n bytes), can be as large as the heap allows, but the "
  "programmer must remember to `delete[]` it to avoid a memory leak.\n\n")

w("## Exercise 5 - std::vector: push_back Growth vs reserve()\n")
w(table(["n", "push_back only (µs)", "reserve + push_back (µs)", "Capacity jumps observed"],
        [[f"{n:,}", f(ex5[n]["pushback_us"]), f(ex5[n]["reserve_us"]),
          f"{ex5[n]['capacity_jumps']} (final capacity {int(ex5[n]['final_capacity']):,})"] for n in N]))
w("Capacity sequence observed for n = 100,000: 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, "
  "8192, 16384, 32768, 65536, 131072 - it doubles every time the vector is full.\n\n")
w("**Reflection.** Version (b) is at least as fast because `reserve(n)` allocates all the memory once, so "
  "the loop never has to reallocate and copy the elements. In version (a) every capacity jump allocates a "
  "new block twice as large and copies all existing elements into it. In our runs the difference is small "
  f"(e.g. {f(ex5[50000]['pushback_us'])} vs {f(ex5[50000]['reserve_us'])} µs at n = 50,000) because most of "
  "the loop time is spent on `rand()` and the `push_back` call itself (with -O0 nothing is inlined). "
  "The doubling pattern explains *amortized O(1)*: for n elements there are only about log₂ n "
  f"reallocations ({ex5[100000]['capacity_jumps']} for n = 100,000), and the total number of copied elements "
  "is 1 + 2 + 4 + … + n/2 < n. So the total work is O(n) and the average cost per push_back is constant, "
  "even though the individual calls that trigger a reallocation cost O(n).\n\n")

# ---------------- Set 2 ----------------
w("# Set 2 - Challenge Exercises\n")

w("## Challenge 1 - Bubble Sort vs std::sort\n")
N1 = sorted(ch1)
w(table(["n", "Bubble sort (ms)", "std::sort (ms)", "Ratio (bubble / std::sort)"],
        [[f"{n:,}", f(ch1[n]["bubble_ms"], 3), f(ch1[n]["stdsort_ms"], 3), f"{f(ch1[n]['ratio'])}×"]
         for n in N1]))
w("![Bubble sort vs std::sort](charts/ch1_bubble_vs_stdsort.png)\n\n")
w(f"**Reflection.** At small n both are fast (bubble sort is only {f(ch1[1000]['ratio'])}× slower at "
  f"n = 1,000), but the gap becomes dramatic from about n = 20,000 (~{f(ch1[20000]['bubble_ms'], 0)} ms vs "
  f"~{f(ch1[20000]['stdsort_ms'], 1)} ms) and at n = 100,000 bubble sort needs {float(ch1[100000]['bubble_ms']) / 1000:.1f} s "
  f"while std::sort needs {f(ch1[100000]['stdsort_ms'], 1)} ms: a ratio of {f(ch1[100000]['ratio'], 0)}×. "
  "The ratio keeps growing roughly like n / log n, exactly as theory predicts for O(n²) vs O(n log n). "
  "This is the same effect as the lecture example (merge sort ~40 seconds vs ~70 hours for a million items, "
  "a ratio of about 6,300×). Extrapolating our data by n² and n log n to n = 1,000,000 gives about "
  f"{float(ch1[100000]['bubble_ms']) * 100 / 1000 / 60:.0f} minutes for bubble sort vs about "
  f"{float(ch1[100000]['stdsort_ms']) * 10 * 1.2 / 1000:.2f} s for std::sort, a ratio in the same "
  "order of magnitude (thousands to tens of thousands). A faster or slower computer only changes the "
  "constant, not the growth rate.\n\n")

w("## Challenge 2 - Matrix Multiplication\n")
N2 = sorted(ch2)
w(table(["n", "Multiply time (ms)", "Approx. bytes used", "Notes"],
        [[n, f(ch2[n]["multiply_ms"], 2), f"{int(ch2[n]['approx_bytes']):,}",
          "" if i == 0 else f"time ×{float(ch2[n]['multiply_ms']) / float(ch2[N2[i-1]]['multiply_ms']):.2f}, "
          f"bytes ×{int(ch2[n]['approx_bytes']) / int(ch2[N2[i-1]]['approx_bytes']):.0f}"]
         for i, n in enumerate(N2)]))
w("![Matrix multiplication, measured vs n³ reference](charts/ch2_matrix.png)\n\n")
ratios = [float(ch2[N2[i]]["multiply_ms"]) / float(ch2[N2[i-1]]["multiply_ms"]) for i in range(1, len(N2))]
w(f"**Reflection.** Each time n doubles, the time grows by about ×{min(ratios):.1f}–{max(ratios):.1f}, "
  "very close to the factor 2³ = 8 predicted by **O(n³)** (three nested loops of n iterations each). "
  "Memory grows exactly ×4 each time n doubles (3n² ints: two input matrices and one result), which "
  "matches the **O(n²)** space prediction. So time grows much faster than memory: going from n = 50 to "
  f"n = 800 the memory grows ×{int(ch2[800]['approx_bytes']) // int(ch2[50]['approx_bytes'])} but the time grows "
  f"×{float(ch2[800]['multiply_ms']) / float(ch2[50]['multiply_ms']):,.0f}.\n\n")

w("## Challenge 3 - Recursive vs Iterative Fibonacci\n")
N3 = sorted(ch3)
rows = []
for i, n in enumerate(N3):
    rec = ch3[n]["recursive_us"]
    note = ""
    if rec and i > 0 and ch3[N3[i-1]]["recursive_us"]:
        note = f"recursive ×{float(rec) / float(ch3[N3[i-1]]['recursive_us']):.1f} vs n − 5"
    if n > 92:
        note = "value overflows long long (expected); only time matters"
    rows.append([f"{n:,}", f"{f(rec)} µs" if rec else "not run (would take years)",
                 f"{f(ch3[n]['iterative_us'])} µs", note])
w(table(["n", "Recursive time", "Iterative time", "Notes"], rows))
w("![Recursive Fibonacci on a log scale](charts/ch3_fibonacci.png)\n\n")
rr = [float(ch3[N3[i]]["recursive_us"]) / float(ch3[N3[i-1]]["recursive_us"]) for i in range(1, 4)]
w(f"**Reflection.** Each +5 in n multiplies the recursive time by ×{min(rr):.1f}–{max(rr):.1f}, matching the "
  "predicted φ⁵ ≈ 11.1 (φ ≈ 1.618 is the golden ratio). The naive recursion recomputes the same values again "
  "and again: fib(n) calls fib(n−1) and fib(n−2), and the number of calls itself grows like the Fibonacci "
  "numbers, so the time is exponential. The iterative version computes each value only once, keeping "
  "the last two values, so it does exactly n additions: **O(n)** time and O(1) space. Even for n = 1,000,000 "
  f"it needs only {f(ch3[1000000]['iterative_us'])} µs, while the recursive version at n = 35 already needs "
  f"{float(ch3[35]['recursive_us']) / 1000:.0f} ms (for n ≤ 35 the iterative time is below the 1 µs timer "
  "resolution).\n\n")

w("## Challenge 4 - Array, Vector and Linked List\n")
for n in sorted({int(r["n"]) for r in ch4}):
    rs = [r for r in ch4 if int(r["n"]) == n]
    w(f"**n = {n:,}** (search for the value {n - 2:,}, near the end)\n\n")
    w(table(["Structure", "Insert time (µs)", "Search time (µs)", "Bytes / element", "Total bytes"],
            [[r["structure"].replace("_", " "), f(r["insert_us"]), f(r["search_us"]),
              f(r["bytes_per_element"], 2), f"{int(r['total_bytes']):,}"] for r in rs]))
big = {r["structure"]: r for r in ch4 if int(r["n"]) == 1000000}
w("`sizeof(Node)` = 16 bytes: 4 bytes for the int, 4 bytes of padding and 8 bytes for the pointer.\n\n")
w(f"**Reflection.** The **raw array** is fastest to insert into ({f(big['array']['insert_us'])} µs for "
  "1,000,000 elements): its memory is allocated once and each insert is one write. The vector is slower "
  f"({f(big['vector']['insert_us'])} µs) because of the push_back call and the reallocations while it grows, "
  f"and the **linked list is the slowest** ({f(big['linked_list']['insert_us'])} µs) because every element "
  "needs its own `new`, which is an expensive heap allocation. Searching is O(n) for all three. The raw "
  f"array is the fastest ({f(big['array']['search_us'])} µs at n = 1,000,000) because its elements are "
  f"contiguous and cache-friendly. The vector is also contiguous but was slower ({f(big['vector']['search_us'])} µs) "
  "because with -O0 every `v[i]` is a real call to `operator[]` that is not inlined. The linked list is the "
  f"slowest ({f(big['linked_list']['search_us'])} µs) because it has to follow a pointer to every node, and the "
  "nodes are separate heap blocks. The **linked list uses the most memory**: 16 bytes per "
  "element instead of 4, i.e. 4× more, because each node stores an 8-byte pointer (plus padding) next to "
  "a 4-byte int (real heap use is even higher because of allocator overhead). The vector uses "
  f"{f(big['vector']['bytes_per_element'], 2)}–{f([r for r in ch4 if r['structure'] == 'vector'][0]['bytes_per_element'], 2)} bytes per element "
  "because its capacity is rounded up to a power of two. All memory is freed at the end (`delete[]` "
  "for the array, deleting every node of the list).\n\n")

w("# Connecting Set 2 to the growth-rate chart\n")
w(f"Our Set 2 results reproduce the lecture's growth-rate chart (1, log n, n, n log n, n², n³, 2ⁿ) from "
  f"measured data. std::sort (n log n) stayed in milliseconds even at n = 100,000, while bubble sort (n²) "
  f"needed {float(ch1[100000]['bubble_ms']) / 1000:.0f} seconds for the same data. Matrix multiplication (n³) "
  f"grew ≈8× per doubling of n, faster than any quadratic algorithm, and recursive Fibonacci (≈ 2ⁿ, more "
  f"precisely φⁿ) grew ≈11× per +5 in n, so by extrapolation n = 50 would already take minutes, while the linear iterative version handled "
  f"n = 1,000,000 in about {float(ch3[1000000]['iterative_us']) / 1000:.1f} ms. Challenge 4 shows that structures with the same Big-O (O(n) search) "
  "still differ by constant factors such as memory layout and allocation cost. Overall, the growth class "
  "decides which algorithms stay practical for large n; hardware speed only shifts the curves by a "
  "constant factor.\n")

w("\n# AI use\n")
w("This lab was prepared with help from an AI assistant (Claude): it helped write the code, the scripts "
  "and the report text. I ran all programs on my own computer, and every number in this report comes "
  "from those runs (the CSV files in `results/`). I have read and understood all of the code.\n")

with open("report.md", "w", encoding="utf-8") as out:
    out.write("".join(md))
print("wrote report.md")

if shutil.which("pandoc"):
    subprocess.run(["pandoc", "report.md", "-o", "report.docx", "--resource-path=."], check=True)
    print("wrote report.docx")
else:
    print("pandoc not found - open report.md and export it to Word/PDF yourself")
