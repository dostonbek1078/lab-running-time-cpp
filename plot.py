"""Draws the Time-vs-n charts from the CSV files in results/.
Run from the repository root after run_all:  python3 plot.py
"""
import csv
import os

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

os.makedirs("charts", exist_ok=True)
plt.rcParams.update({"font.size": 10, "axes.grid": True, "grid.alpha": 0.3})
BLUE, ORANGE, GREEN = "#2563eb", "#ea580c", "#16a34a"


def read(name):
    with open(os.path.join("results", name), newline="") as f:
        return list(csv.DictReader(f))


def save(fig, name):
    fig.tight_layout()
    fig.savefig(os.path.join("charts", name), dpi=150)
    plt.close(fig)
    print("saved charts/" + name)


# 1) Exercise 1 (sum) vs Exercise 3 (bubble sort)
ex3 = read("ex3.csv")
n = [int(r["n"]) for r in ex3]
sum_us = [float(r["sum_avg_us"]) for r in ex3]
bub_us = [float(r["bubble_avg_us"]) for r in ex3]

fig, (a1, a2) = plt.subplots(1, 2, figsize=(11, 4.2))
a1.plot(n, [t / 1000 for t in sum_us], "o-", color=BLUE, label="Array sum - O(n)")
a1.plot(n, [t / 1000 for t in bub_us], "s-", color=ORANGE, label="Bubble sort - O(n²)")
a1.set(title="Ex 1 vs Ex 3 - linear scale", xlabel="n", ylabel="time (ms)")
a1.legend()
a2.loglog(n, sum_us, "o-", color=BLUE, label="Array sum (slope ≈ 1)")
a2.loglog(n, bub_us, "s-", color=ORANGE, label="Bubble sort (slope ≈ 2)")
a2.set(title="Ex 1 vs Ex 3 - log-log scale", xlabel="n", ylabel="time (µs)")
a2.legend()
save(fig, "ex1_vs_ex3.png")

# 2) Challenge 1: bubble sort vs std::sort
ch1 = read("ch1.csv")
n = [int(r["n"]) for r in ch1]
b = [float(r["bubble_ms"]) for r in ch1]
s = [float(r["stdsort_ms"]) for r in ch1]
fig, (a1, a2) = plt.subplots(1, 2, figsize=(11, 4.2))
a1.plot(n, b, "s-", color=ORANGE, label="Bubble sort - O(n²)")
a1.plot(n, s, "o-", color=BLUE, label="std::sort - O(n log n)")
a1.set(title="Challenge 1 - linear scale", xlabel="n", ylabel="time (ms)")
a1.legend()
a2.loglog(n, b, "s-", color=ORANGE, label="Bubble sort")
a2.loglog(n, s, "o-", color=BLUE, label="std::sort")
a2.set(title="Challenge 1 - log-log scale", xlabel="n", ylabel="time (ms)")
a2.legend()
save(fig, "ch1_bubble_vs_stdsort.png")

# 3) Challenge 2: matrix multiplication
ch2 = read("ch2.csv")
n = [int(r["n"]) for r in ch2]
t = [float(r["multiply_ms"]) for r in ch2]
fig, ax = plt.subplots(figsize=(6, 4.2))
ax.loglog(n, t, "o-", color=GREEN, label="measured")
ax.loglog(n, [t[0] * (k / n[0]) ** 3 for k in n], "--", color="gray", label="n³ reference")
ax.set(title="Challenge 2 - matrix multiplication", xlabel="n", ylabel="time (ms)")
ax.legend()
save(fig, "ch2_matrix.png")

# 4) Challenge 3: recursive Fibonacci
ch3 = [r for r in read("ch3.csv") if r["recursive_us"]]
n = [int(r["n"]) for r in ch3]
t = [float(r["recursive_us"]) for r in ch3]
fig, ax = plt.subplots(figsize=(6, 4.2))
ax.semilogy(n, t, "o-", color=ORANGE, label="recursive (measured)")
ax.semilogy(n, [t[0] * 1.618 ** (k - n[0]) for k in n], "--", color="gray", label="φⁿ reference")
ax.set(title="Challenge 3 - recursive Fibonacci (log y)", xlabel="n", ylabel="time (µs)")
ax.legend()
save(fig, "ch3_fibonacci.png")
