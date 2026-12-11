#!/bin/bash
# Compiles all 9 programs with optimisations OFF and runs them.
# Run from the repository root:  bash run_all.sh
set -e
mkdir -p bin results
for f in set1/*.cpp set2/*.cpp; do
  name=$(basename "$f" .cpp)
  echo "Compiling $f"
  g++ -O0 -std=c++17 -Wall -Wextra "$f" -o "bin/$name"
done
for f in set1/*.cpp set2/*.cpp; do
  name=$(basename "$f" .cpp)
  echo; echo "================ $name ================"
  "./bin/$name" | tee "results/${name}_output.txt"
done
echo; echo "Done. CSV files are in results/. Now run: python3 plot.py && python3 make_report.py"
