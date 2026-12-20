#!/bin/bash
# ============================================================
#  Stress tester (Linux / macOS / Git Bash)   — SHIV4M AN4ND
# ============================================================
#  Finds an input where your solution gives a different answer
#  from a slow but surely-correct brute force.
#
#  You need 3 files in the same folder:
#    sol.cpp    -> your solution (the one that gets WA)
#    brute.cpp  -> a simple, slow, obviously correct solution
#    gen.cpp    -> random test generator (prints ONE small test)
#
#  Run:
#    chmod +x stress.sh     (first time only)
#    ./stress.sh            (1000 tests)
#    ./stress.sh 5000       (5000 tests)
#
#  When it finds a difference it stops and prints the input and both
#  outputs. The failing input is saved in input.txt.
# ============================================================

TESTS=${1:-1000}

echo "Compiling..."
for f in sol brute gen; do
    g++ -std=c++17 -O2 "$f.cpp" -o "$f" || { echo "Compile error in $f.cpp"; exit 1; }
done

for ((i = 1; i <= TESTS; i++)); do
    ./gen "$i" > input.txt
    ./sol < input.txt > out_sol.txt 2>/dev/null || { echo "Test $i: sol CRASHED (runtime error)"; cat input.txt; exit 1; }
    ./brute < input.txt > out_brute.txt 2>/dev/null

    # -w ignores differences in spaces / trailing whitespace, like most judges
    if ! diff -w out_sol.txt out_brute.txt > /dev/null; then
        echo "WRONG ANSWER on test $i"
        echo "----- input -----";  cat input.txt
        echo "----- sol -----";    cat out_sol.txt
        echo "----- brute -----";  cat out_brute.txt
        exit 1
    fi
    if ((i % 100 == 0)); then echo "$i tests passed"; fi
done

echo "All $TESTS tests passed"
