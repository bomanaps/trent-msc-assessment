# Trent MSc Assessment — Programming Task

**Problem:** Longest Substring Without Repeating Characters
**Language:** C++

## Files

| File | Description |
|---|---|
| `solution.cpp` | Full implementation with correctness tests and large-input performance tests |
| `WRITEUP.md` | Complete write-up: problem statement, algorithm, complexity analysis, and test results |

## How to Compile and Run

```bash
g++ -O2 -std=c++17 -o solution solution.cpp
./solution
```

Requires a C++17-compatible compiler (GCC 7+ or Clang 5+).

## What the Output Shows

Running `./solution` produces two sections:

1. **Correctness Tests** — 14 test cases covering the provided examples and edge cases
2. **Large-Input Performance Tests** — strings up to 10 million characters with timing results that demonstrate O(n) behaviour empirically