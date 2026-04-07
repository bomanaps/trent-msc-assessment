# Programming Task Write-Up
## Longest Substring Without Repeating Characters

**Submitted by:** Mercy
**Language:** C++
**Compiled with:** `g++ -O2 -std=c++17`

---

## 1. Problem Statement

Given a string `s`, find the length of the longest **substring** — a contiguous sequence of characters — that contains no repeating characters.

**Examples provided:**

| Input | Output | Longest substring |
|---|---|---|
| `"abcabcbb"` | 3 | `"abc"` |
| `"bbbbb"` | 1 | `"b"` |
| `"pwwkew"` | 3 | `"wke"` |

**Constraints:**
- The length of `s` can be very large — up to millions of characters
- `s` consists of English letters, digits, symbols, and spaces

An important clarification from Example 3: the answer must be a **substring** (characters in a contiguous block), not a subsequence. `"pwke"` appears in `"pwwkew"` as a subsequence but not as a substring, so it is not a valid answer.

---

## 2. Approaches Considered

### Approach 1 — Brute Force: O(n³)

The most straightforward approach is to check every possible pair of start and end positions in the string, extract the substring, and test whether all characters in it are unique.

```
for start = 0 to n-1:
    for end = start to n-1:
        if all characters in s[start..end] are unique:
            update maxLen
```

This requires three levels of work: iterating over all start positions (O(n)), all end positions (O(n)), and scanning each substring to check for uniqueness (O(n)). The total time complexity is **O(n³)**.

On a string of 1 million characters this would require on the order of 10¹⁸ operations. Even at a billion operations per second, that would take over a billion seconds — completely impractical. I ruled this out immediately.

### Approach 2 — Brute Force with a Set: O(n²)

An improvement uses a Set to track characters in the current substring. For each starting position, expand rightward one character at a time, adding each character to the Set. Stop when a duplicate is found.

```
for start = 0 to n-1:
    clear the set
    for end = start to n-1:
        if s[end] is in the set: break
        add s[end] to the set
        update maxLen
```

This reduces the inner work to O(1) per character using the Set, giving **O(n²)** overall. Better, but still too slow for inputs in the millions — 10¹² operations in the worst case.

### Approach 3 — Sliding Window with a Fixed Array: O(n)

The key insight that leads to the optimal solution is this: instead of restarting from each position, I can maintain a **window** `[left, right]` over the string and slide it forward. When a duplicate character is found at `right`, I do not need to start the window over from scratch — I can **jump** `left` directly past the previous occurrence of that character in one step.

To make that jump in O(1) time, I track the **most recent index** at which each character was seen. Since the constraint specifies English letters, digits, symbols, and spaces — all of which fall within printable ASCII (character codes 32 through 126) — the full ASCII table has only 128 entries. A fixed array of size 128, indexed by ASCII value, gives guaranteed O(1) lookup with no hash collisions, no dynamic allocation, and minimal memory use. This is the approach I implemented.

---

## 3. Algorithm

### Data Structures

```
int lastSeen[128]   — lastSeen[c] = most recent index where character c appeared.
                      Initialised to -1 for all entries ("never seen").
int left            — left boundary of the current window. Starts at 0.
int maxLen          — length of the longest valid window found so far. Starts at 0.
```

### Logic

For each index `right` from 0 to n-1:

1. Let `c = ASCII value of s[right]`
2. If `lastSeen[c] >= left`, the character `s[right]` is inside the current window — it is a duplicate. Move `left` to `lastSeen[c] + 1`, jumping past it.
3. Update `lastSeen[c] = right`
4. Update `maxLen = max(maxLen, right - left + 1)`

Return `maxLen`.

### Step-by-Step Trace on `"abcabcbb"`

```
Initialise: lastSeen all -1, left = 0, maxLen = 0

right=0, c='a'(97)  lastSeen[97]=-1 < left(0), no jump.
                    lastSeen[97]=0. window=[0,0], len=1. maxLen=1.

right=1, c='b'(98)  lastSeen[98]=-1 < left(0), no jump.
                    lastSeen[98]=1. window=[0,1], len=2. maxLen=2.

right=2, c='c'(99)  lastSeen[99]=-1 < left(0), no jump.
                    lastSeen[99]=2. window=[0,2], len=3. maxLen=3.

right=3, c='a'(97)  lastSeen[97]=0 >= left(0). Jump: left = 0+1 = 1.
                    lastSeen[97]=3. window=[1,3], len=3. maxLen=3.

right=4, c='b'(98)  lastSeen[98]=1 >= left(1). Jump: left = 1+1 = 2.
                    lastSeen[98]=4. window=[2,4], len=3. maxLen=3.

right=5, c='c'(99)  lastSeen[99]=2 >= left(2). Jump: left = 2+1 = 3.
                    lastSeen[99]=5. window=[3,5], len=3. maxLen=3.

right=6, c='b'(98)  lastSeen[98]=4 >= left(3). Jump: left = 4+1 = 5.
                    lastSeen[98]=6. window=[5,6], len=2. maxLen=3.

right=7, c='b'(98)  lastSeen[98]=6 >= left(5). Jump: left = 6+1 = 7.
                    lastSeen[98]=7. window=[7,7], len=1. maxLen=3.

Return 3.  Correct.
```

---

## 4. Source Code

```cpp
#include <iostream>
#include <string>
#include <chrono>
#include <random>
#include <cassert>

int longestSubstring(const std::string& s) {
    int lastSeen[128];
    for (int i = 0; i < 128; i++) lastSeen[i] = -1;

    int maxLen = 0;
    int left   = 0;

    for (int right = 0; right < (int)s.size(); right++) {
        int c = (unsigned char)s[right];

        if (lastSeen[c] >= left) {
            left = lastSeen[c] + 1;
        }

        lastSeen[c] = right;

        int windowSize = right - left + 1;
        if (windowSize > maxLen) maxLen = windowSize;
    }

    return maxLen;
}
```

The full file (including all test cases and large-input tests) is provided in `solution.cpp`.

---

## 5. Time and Space Complexity Analysis

This is a step-by-step justification of both complexity claims.

### 5.1 Time Complexity: O(n)

Let n = the length of the string.

**The outer loop runs exactly n times.**
`right` starts at 0 and increments by 1 each iteration until it reaches n-1. There are no inner loops, no recursion, and no nested traversals. The loop body executes exactly n times total.

**Every operation inside the loop is O(1).**

| Operation | Cost | Reason |
|---|---|---|
| `int c = (unsigned char)s[right]` | O(1) | Single array access by index |
| `lastSeen[c] >= left` | O(1) | Direct array access; `lastSeen` has fixed size 128 |
| `left = lastSeen[c] + 1` | O(1) | Arithmetic and assignment |
| `lastSeen[c] = right` | O(1) | Direct array write |
| `right - left + 1` | O(1) | Arithmetic |
| `if (windowSize > maxLen)` | O(1) | Single comparison |

**`left` moves forward at most n times across all iterations.**
`left` starts at 0 and only ever increases — it never decreases. Its maximum possible value is n. Therefore, across the entire run of the algorithm, `left` moves a total of at most n steps. This is a crucial observation: it means the total number of "jump" operations across all n iterations of the outer loop is bounded by n.

**Total work:**
- `right` advances n times
- `left` advances a combined total of at most n times
- All other operations per iteration are O(1)

Total operations ≤ 2n → **Time complexity is O(n).**

**Why this is optimal:**
Any correct algorithm must read every character at least once, which alone requires O(n) time. Since my algorithm achieves O(n), it is asymptotically optimal — it cannot be improved in terms of time complexity class.

**Comparison with other approaches:**

| Approach | Time Complexity |
|---|---|
| Brute force (check all substrings) | O(n³) |
| Sliding window with set, left moves one step at a time | O(n) worst case but slower constant |
| **Sliding window with fixed array (this solution)** | **O(n), tightest constant** |

The key advantage of the fixed array over a set-based sliding window is the jump: when a duplicate is found, `left` moves directly to the correct position in O(1) rather than inching forward one step at a time until the duplicate is cleared.

---

### 5.2 Space Complexity: O(1)

**The `lastSeen` array has a fixed size of 128, independent of n.**
It does not grow as the input grows. Whether n = 10 or n = 10,000,000, the array always occupies exactly 128 integers = 128 × 4 bytes = 512 bytes.

**All other variables are scalar.**

| Variable | Space |
|---|---|
| `lastSeen[128]` | 512 bytes (fixed) |
| `left`, `right`, `maxLen`, `c`, `windowSize` | 5 integers = 20 bytes (fixed) |
| Input string `s` | O(n) — provided externally, not allocated by the algorithm |

The algorithm allocates **O(1) extra space** regardless of input size.

**Formal statement:**
Space complexity = O(1) auxiliary space, O(n) for the input itself (which is not counted as extra space used by the algorithm, since it was given).

**Why 128 is sufficient:**
The constraint states the string contains English letters, digits, symbols, and spaces. All of these are printable ASCII characters with codes ranging from 32 (space) to 126 (~). All fit within a 128-entry array. If the input ever contained a character with ASCII code ≥ 128 (i.e., extended ASCII or multibyte encodings), the algorithm would need to be adapted — but for this problem's constraints, 128 is correct and sufficient.

---

## 6. Test Results

The following output was produced by compiling and running `solution.cpp` on this machine.

**Compile command:**
```
g++ -O2 -std=c++17 -o solution solution.cpp
```

**Full output:**

```
=== Correctness Tests ===

[PASS] "abcabcbb"  -> expected 3, got 3
[PASS] "bbbbb"     -> expected 1, got 1
[PASS] "pwwkew"    -> expected 3, got 3
[PASS] ""          -> expected 0, got 0
[PASS] "a"         -> expected 1, got 1
[PASS] "aa"        -> expected 1, got 1
[PASS] "au"        -> expected 2, got 2
[PASS] " "         -> expected 1, got 1
[PASS] "a b"       -> expected 3, got 3
[PASS] abcdef...z  -> expected 26, got 26
[PASS] "aab"       -> expected 2, got 2
[PASS] "abcc"      -> expected 3, got 3
[PASS] "123!@#"    -> expected 6, got 6
[PASS] "a1 !a"     -> expected 4, got 4

All correctness tests passed.

=== Large-Input Performance Tests ===

Test 1 | Random printable ASCII
  Input size : 10000000 characters
  Result     : 49
  Time       : 8.05542 ms

Test 2 | All identical characters ('z')
  Input size : 10000000 characters
  Result     : 1
  Time       : 8.08571 ms

Test 3 | Cycling alphabet (abcabc...)
  Input size : 10000000 characters
  Result     : 26
  Time       : 8.32433 ms

Test 4 | Scaling test (random input, fixed seed)
  Demonstrates that time grows linearly with input size.

  n = 1000000  | result = 45 | time = 0.818584 ms
  n = 5000000  | result = 46 | time = 3.97487  ms
  n = 10000000 | result = 50 | time = 8.06087  ms
```

### Observations from the Results

**All 14 correctness tests pass**, covering the three provided examples plus eleven additional edge cases including the empty string, single character, space character, digits, symbols, and mixed input.

**The large-input tests confirm O(n) behaviour empirically.**
Test 4 is the most informative. Using a fixed random seed to keep the input consistent across runs:

| n | Time (ms) | Ratio to n=1M |
|---|---|---|
| 1,000,000 | 0.818 ms | 1.0x |
| 5,000,000 | 3.975 ms | 4.86x |
| 10,000,000 | 8.061 ms | 9.85x |

A 5x increase in input size produces a 4.86x increase in time. A 10x increase produces a 9.85x increase. This near-perfect linear scaling is exactly what O(n) predicts. If the algorithm were O(n²), a 10x increase in input would produce a ~100x increase in time — which is clearly not observed.

**All three patterns (random, all-same, cycling) run in approximately the same time (~8ms for 10M characters)**, confirming that the algorithm has no particularly bad worst case. Even the all-identical-characters input — where `left` jumps every single iteration — completes in 8.09ms, indistinguishable from the random case. This is consistent with the theoretical analysis: regardless of the input pattern, `left` moves a combined total of at most n steps.

---

## 7. Conclusion

I implemented the longest substring without repeating characters problem using a sliding window algorithm with a fixed-size array of 128 integers indexed by ASCII value. The algorithm achieves:

- **Time complexity: O(n)** — each character is processed at most twice (once by `right`, at most once contributing to a `left` jump), and all operations per step are O(1) due to direct array indexing
- **Space complexity: O(1)** — the fixed-size array of 128 integers does not grow with input size

The empirical results on inputs up to 10 million characters confirm the theoretical analysis: time scales linearly with input size, and 10 million characters are processed in approximately 8 milliseconds across all tested input patterns.
