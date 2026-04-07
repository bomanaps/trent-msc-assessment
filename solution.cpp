/*
 * Longest Substring Without Repeating Characters
 *
 * Problem:
 *   Given a string s, find the length of the longest substring
 *   without repeating characters.
 *
 * Approach: Sliding Window with a fixed-size array (ASCII index)
 *
 * Author: Mercy
 */

#include <iostream>
#include <string>
#include <chrono>
#include <random>
#include <cassert>

// ---------------------------------------------------------------------------
// Core Algorithm
// ---------------------------------------------------------------------------
//
// We maintain a window [left, right] over the string using two integer
// pointers. A fixed array lastSeen[128] records, for each ASCII character,
// the most recent index at which that character was seen. The array is
// initialised to -1 (meaning "not yet seen").
//
// For each position right:
//   - If s[right] was seen before AND its stored index falls inside the
//     current window (>= left), we move left to lastSeen[s[right]] + 1,
//     jumping past the previous occurrence in one step.
//   - We always update lastSeen[s[right]] = right.
//   - We update maxLen if the current window is the largest seen.
//
// Because left never moves backward and right advances exactly once per
// iteration, every character is processed at most twice across the entire
// run, giving O(n) time.
// ---------------------------------------------------------------------------

int longestSubstring(const std::string& s) {
    // lastSeen[c] = last index where character c was seen; -1 if never seen.
    // Size 128 covers the full ASCII table (characters 0-127).
    int lastSeen[128];
    for (int i = 0; i < 128; i++) lastSeen[i] = -1;

    int maxLen = 0;
    int left   = 0;

    for (int right = 0; right < (int)s.size(); right++) {
        int c = (unsigned char)s[right]; // ASCII value used as array index

        // If this character is inside the current window, shrink from left.
        if (lastSeen[c] >= left) {
            left = lastSeen[c] + 1;
        }

        lastSeen[c] = right;

        int windowSize = right - left + 1;
        if (windowSize > maxLen) maxLen = windowSize;
    }

    return maxLen;
}

// ---------------------------------------------------------------------------
// Correctness Tests
// ---------------------------------------------------------------------------

void runTests() {
    std::cout << "=== Correctness Tests ===\n\n";

    // --- Provided examples ---
    assert(longestSubstring("abcabcbb") == 3);
    std::cout << "[PASS] \"abcabcbb\"  -> expected 3, got "
              << longestSubstring("abcabcbb") << "\n";

    assert(longestSubstring("bbbbb") == 1);
    std::cout << "[PASS] \"bbbbb\"     -> expected 1, got "
              << longestSubstring("bbbbb") << "\n";

    assert(longestSubstring("pwwkew") == 3);
    std::cout << "[PASS] \"pwwkew\"    -> expected 3, got "
              << longestSubstring("pwwkew") << "\n";

    // --- Edge cases ---

    // Empty string
    assert(longestSubstring("") == 0);
    std::cout << "[PASS] \"\"          -> expected 0, got "
              << longestSubstring("") << "\n";

    // Single character
    assert(longestSubstring("a") == 1);
    std::cout << "[PASS] \"a\"         -> expected 1, got "
              << longestSubstring("a") << "\n";

    // Two identical characters
    assert(longestSubstring("aa") == 1);
    std::cout << "[PASS] \"aa\"        -> expected 1, got "
              << longestSubstring("aa") << "\n";

    // Two different characters
    assert(longestSubstring("au") == 2);
    std::cout << "[PASS] \"au\"        -> expected 2, got "
              << longestSubstring("au") << "\n";

    // Space is a valid character
    assert(longestSubstring(" ") == 1);
    std::cout << "[PASS] \" \"         -> expected 1, got "
              << longestSubstring(" ") << "\n";

    // String with spaces and letters
    assert(longestSubstring("a b") == 3);
    std::cout << "[PASS] \"a b\"       -> expected 3, got "
              << longestSubstring("a b") << "\n";

    // Full lowercase alphabet (all unique)
    assert(longestSubstring("abcdefghijklmnopqrstuvwxyz") == 26);
    std::cout << "[PASS] abcdef...z  -> expected 26, got "
              << longestSubstring("abcdefghijklmnopqrstuvwxyz") << "\n";

    // Repeat starts immediately
    assert(longestSubstring("aab") == 2);
    std::cout << "[PASS] \"aab\"       -> expected 2, got "
              << longestSubstring("aab") << "\n";

    // Repeat at the end
    assert(longestSubstring("abcc") == 3);
    std::cout << "[PASS] \"abcc\"      -> expected 3, got "
              << longestSubstring("abcc") << "\n";

    // Digits and symbols
    assert(longestSubstring("123!@#") == 6);
    std::cout << "[PASS] \"123!@#\"    -> expected 6, got "
              << longestSubstring("123!@#") << "\n";

    // Mixed: letters, digits, symbols, spaces
    assert(longestSubstring("a1 !a") == 4);
    std::cout << "[PASS] \"a1 !a\"     -> expected 4, got "
              << longestSubstring("a1 !a") << "\n";

    std::cout << "\nAll correctness tests passed.\n";
}

// ---------------------------------------------------------------------------
// Large-Input Performance Tests
// ---------------------------------------------------------------------------
//
// These tests generate strings of up to 10,000,000 characters to verify that
// the algorithm runs efficiently on large inputs and to demonstrate O(n)
// behaviour empirically. Three patterns are used:
//
//   1. Random printable ASCII  — typical case
//   2. All identical characters — worst case for window jumps (left moves
//      every single step)
//   3. Cycling alphabet (abcabc...) — window size stays bounded at 26
// ---------------------------------------------------------------------------

void largeInputTest() {
    std::cout << "\n=== Large-Input Performance Tests ===\n\n";

    const int N = 10000000; // 10 million characters

    // --- Test 1: Random printable ASCII ---
    {
        std::string s(N, ' ');
        std::mt19937 rng(42); // fixed seed for reproducibility
        // Printable ASCII: characters 32 (space) through 126 (~), giving 95
        // distinct characters.
        std::uniform_int_distribution<int> dist(32, 126);
        for (int i = 0; i < N; i++) s[i] = static_cast<char>(dist(rng));

        auto start  = std::chrono::high_resolution_clock::now();
        int  result = longestSubstring(s);
        auto end    = std::chrono::high_resolution_clock::now();
        double ms   = std::chrono::duration<double, std::milli>(end - start).count();

        std::cout << "Test 1 | Random printable ASCII\n";
        std::cout << "  Input size : " << N << " characters\n";
        std::cout << "  Result     : " << result << "\n";
        std::cout << "  Time       : " << ms << " ms\n\n";
    }

    // --- Test 2: All identical characters ('z') ---
    {
        std::string s(N, 'z');

        auto start  = std::chrono::high_resolution_clock::now();
        int  result = longestSubstring(s);
        auto end    = std::chrono::high_resolution_clock::now();
        double ms   = std::chrono::duration<double, std::milli>(end - start).count();

        std::cout << "Test 2 | All identical characters ('z')\n";
        std::cout << "  Input size : " << N << " characters\n";
        std::cout << "  Result     : " << result << "\n";
        std::cout << "  Time       : " << ms << " ms\n\n";
    }

    // --- Test 3: Cycling alphabet (abcabc...) ---
    {
        std::string s(N, 'a');
        for (int i = 0; i < N; i++) s[i] = static_cast<char>('a' + (i % 26));

        auto start  = std::chrono::high_resolution_clock::now();
        int  result = longestSubstring(s);
        auto end    = std::chrono::high_resolution_clock::now();
        double ms   = std::chrono::duration<double, std::milli>(end - start).count();

        std::cout << "Test 3 | Cycling alphabet (abcabc...)\n";
        std::cout << "  Input size : " << N << " characters\n";
        std::cout << "  Result     : " << result << "\n";
        std::cout << "  Time       : " << ms << " ms\n\n";
    }

    // --- Test 4: Scaling test (1M, 5M, 10M) to show linear growth ---
    std::cout << "Test 4 | Scaling test (random input, fixed seed)\n";
    std::cout << "  Demonstrates that time grows linearly with input size.\n\n";

    for (int size : {1000000, 5000000, 10000000}) {
        std::string s(size, ' ');
        std::mt19937 rng(99);
        std::uniform_int_distribution<int> dist(32, 126);
        for (int i = 0; i < size; i++) s[i] = static_cast<char>(dist(rng));

        auto start  = std::chrono::high_resolution_clock::now();
        int  result = longestSubstring(s);
        auto end    = std::chrono::high_resolution_clock::now();
        double ms   = std::chrono::duration<double, std::milli>(end - start).count();

        std::cout << "  n = " << size
                  << " | result = " << result
                  << " | time = " << ms << " ms\n";
    }
}

// ---------------------------------------------------------------------------
// Entry Point
// ---------------------------------------------------------------------------

int main() {
    runTests();
    largeInputTest();
    return 0;
}
