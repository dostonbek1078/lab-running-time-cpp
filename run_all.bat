@echo off
REM Compiles all 9 programs with optimisations OFF and runs them (needs g++ / MinGW in PATH).
REM Run from the repository root:  run_all.bat
if not exist bin mkdir bin
if not exist results mkdir results
for %%f in (set1\*.cpp set2\*.cpp) do (
  echo Compiling %%f
  g++ -O0 -std=c++17 -Wall -Wextra %%f -o bin\%%~nf.exe || exit /b 1
)
for %%f in (set1\*.cpp set2\*.cpp) do (
  echo.
  echo ================ %%~nf ================
  bin\%%~nf.exe > results\%%~nf_output.txt
  type results\%%~nf_output.txt
)
echo.
echo Done. CSV files are in results\. Now run: python plot.py ^&^& python make_report.py
