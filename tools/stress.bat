@echo off
REM ============================================================
REM  Stress tester (Windows Command Prompt)   - SHIV4M AN4ND
REM ============================================================
REM  Finds an input where your solution gives a different answer
REM  from a slow but surely-correct brute force.
REM
REM  You need 3 files in the same folder:
REM    sol.cpp    -> your solution (the one that gets WA)
REM    brute.cpp  -> a simple, slow, obviously correct solution
REM    gen.cpp    -> random test generator (prints ONE small test)
REM
REM  Run:
REM    stress.bat          (1000 tests)
REM    stress.bat 5000     (5000 tests)
REM
REM  Needs g++ (MinGW / MSYS2) on your PATH.
REM ============================================================
setlocal enabledelayedexpansion

set TESTS=%1
if "%TESTS%"=="" set TESTS=1000

echo Compiling...
for %%f in (sol brute gen) do (
    g++ -std=c++17 -O2 %%f.cpp -o %%f.exe
    if errorlevel 1 ( echo Compile error in %%f.cpp & exit /b 1 )
)

for /l %%i in (1,1,%TESTS%) do (
    gen.exe %%i > input.txt
    sol.exe < input.txt > out_sol.txt 2>nul
    if errorlevel 1 (
        echo Test %%i: sol CRASHED ^(runtime error^)
        type input.txt
        exit /b 1
    )
    brute.exe < input.txt > out_brute.txt 2>nul

    REM /w ignores differences in spaces
    fc /w out_sol.txt out_brute.txt > nul
    if errorlevel 1 (
        echo WRONG ANSWER on test %%i
        echo ----- input -----
        type input.txt
        echo ----- sol -----
        type out_sol.txt
        echo ----- brute -----
        type out_brute.txt
        exit /b 1
    )
    set /a mod=%%i %% 100
    if !mod!==0 echo %%i tests passed
)

echo All %TESTS% tests passed
