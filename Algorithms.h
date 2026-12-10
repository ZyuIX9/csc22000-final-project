// Shared declarations for the LIS algorithms, the LDS variant, and the drivers.
// Each algorithm returns a subsequence length and leaves the input unchanged.

// The include guard prevents this header from being processed more than once
// within the same source file during compilation.
#ifndef ALGORITHMS_H
#define ALGORITHMS_H
#include <vector>

// Find the longest strictly increasing subsequence by recursive enumeration.
int lisBruteForce(const std::vector<int>& nums);

// Find the LIS length using a dynamic programming table.
int lisDP(const std::vector<int>& nums);

// Find the longest strictly decreasing subsequence using dynamic programming.
int ldsDP(const std::vector<int>& nums);

// Find the LIS length using minimum tail values and binary search.
int lisBinarySearch(const std::vector<int>& nums);

// Compare the LIS implementations with an expected answer.
// Set brute to false for inputs that are too large for recursive enumeration.
void check(const std::vector<int>& a, int expected, bool brute = true);

// Run the correctness tests for the LIS algorithms and the LDS variant.
void runTests();

// Print timing measurements for several input sizes and distributions as CSV.
void benchmark();
#endif
