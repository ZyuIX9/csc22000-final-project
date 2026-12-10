// Check correctness with known answers, exhaustive inputs, and seeded random inputs.
#include "Algorithms.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Independent small-input oracle: enumerate every subset of input positions.
// Reading selected positions from left to right preserves subsequence order.
// This costs O(n * 2^n) time, so the oracle accepts at most 16 elements.
int oracle(const vector<int> &a)
{
    const size_t n = a.size();
    if (n > 16)
        throw runtime_error("Oracle supports at most 16 elements");
    int best = 0;

    // Each bitmask represents one choice of positions, including the empty choice.
    for (unsigned mask = 0; mask < (1u << n); ++mask)
    {
        int length = 0, last = 0;
        bool valid = true;
        for (size_t i = 0; i < n; ++i)
        {
            // A set bit means that position i belongs to this subsequence.
            if (mask & (1u << i))
            {
                // Compare with last only after selecting the first value.
                // This lets negative values work without needing a sentinel.
                // Equal values are rejected because the increase must be strict.
                if (length > 0 && a[i] <= last)
                {
                    valid = false;
                    break;
                }
                last = a[i];
                ++length;
            }
        }
        if (valid)
            best = max(best, length);
    }
    return best;
}

// Verify each enabled LIS implementation against a supplied expected length.
// The default value of brute is declared in Algorithms.h.
void check(const vector<int> &a, int expected, bool brute)
{
    if (lisDP(a) != expected || lisBinarySearch(a) != expected ||
        (brute && lisBruteForce(a) != expected))
    {
        // Print the failing input before raising an exception handled by main().
        cerr << "FAIL: expected " << expected << " for ";
        for (int x : a)
            cerr << x << ' ';
        cerr << '\n';
        throw runtime_error("Incorrect LIS result");
    }
}

// Generate every array of the requested length using values -1, 0, and 1.
// a contains the current prefix; remaining is the number of positions to fill.
// count is passed by reference so all recursive calls update the same total.
void exhaustiveTests(vector<int> &a, int remaining, int &count)
{
    if (remaining == 0)
    {
        check(a, oracle(a));
        ++count;
        return;
    }
    for (int value = -1; value <= 1; ++value)
    {
        a.push_back(value);
        exhaustiveTests(a, remaining - 1, count);
        a.pop_back(); // Undo the choice before trying the next value.
    }
}

void runTests()
{
    // Fixed examples cover empty and single-element inputs, strict ordering,
    // duplicates, negative numbers, mixed order, and large-magnitude values.
    vector<pair<vector<int>, int>> examples = {
        {{10, 9, 2, 5, 3, 7, 101, 18}, 4},
        {{0, 1, 0, 3, 2, 3}, 4},
        {{7, 7, 7, 7, 7}, 1},
        {{}, 0},
        {{5}, 1},
        {{1, 2, 3, 4, 5}, 5},
        {{5, 4, 3, 2, 1}, 1},
        {{-3, -2, -1, 0}, 4},
        {{10000, 1}, 1},
        {{9999, 10000}, 2},
        {{-10000, 10000, -10000, 10000}, 2},
        {{2, 2, 3, 3, 1, 4}, 3},
        {{3, 5, 6, 2, 4}, 3}};
    for (const auto &test : examples)
        check(test.first, test.second);
    cout << "Fixed cases: " << examples.size() << " passed\n";

    // There are 1 + 3 + 3^2 + ... + 3^7 = 3280 such arrays in total.
    int count = 0;
    vector<int> a;
    for (int n = 0; n <= 7; n++)
        exhaustiveTests(a, n, count);
    cout << "Exhaustive arrays over {-1, 0, 1}, length 0-7: " << count << " passed\n";

    // A fixed seed makes random tests reproducible in the same library setup.
    // Keep arrays short enough to obtain an independent answer from the oracle.
    mt19937 rng(42);
    uniform_int_distribution<int> lengthDist(0, 12);
    uniform_int_distribution<int> valueDist(-10000, 10000);
    for (int t = 0; t < 300; t++)
    {
        vector<int> nums(lengthDist(rng));
        for (int &x : nums)
            x = valueDist(rng);
        check(nums, oracle(nums));
    }
    cout << "Seeded random cases (independent oracle): 300 passed\n";

    // Large inputs have simple known answers. Skip the exponential brute-force
    // method by passing false, and check only DP and binary search.
    vector<int> large(1000);
    iota(large.begin(), large.end(), 0);
    check(large, 1000, false);
    reverse(large.begin(), large.end());
    check(large, 1, false);
    fill(large.begin(), large.end(), 42);
    check(large, 1, false);
    cout << "Large known-answer cases (DP and binary search): 3 passed\n";
    cout << "All LIS tests passed.\n";

    // LDS uses a separate set of known answers because decreasing and increasing
    // subsequences generally have different lengths. These tests also check that
    // equal values cannot extend a strictly decreasing subsequence.
    vector<pair<vector<int>, int>> ldsExamples = {
        {{}, 0},
        {{5}, 1},
        {{1, 2, 3, 4, 5}, 1},
        {{5, 4, 3, 2, 1}, 5},
        {{7, 7, 7, 7}, 1},
        {{-1, -2, -3, -4}, 4},
        {{5, 3, 4, 2, 1}, 4},
        {{10, 9, 2, 5, 3, 7, 101, 18}, 4}};

    for (const auto &test : ldsExamples)
    {
        if (ldsDP(test.first) != test.second)
        {
            throw runtime_error("LDS test failed");
        }
    }

    cout << "LDS fixed cases: " << ldsExamples.size()
         << " passed\n";
    cout << "All LDS tests passed.\n";
}
