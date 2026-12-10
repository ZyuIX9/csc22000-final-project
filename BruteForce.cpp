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

// Explore whether to skip or take the current element.
// i is the next index to consider. previous is the INDEX of the last chosen
// element, or -1 if no element has been chosen yet.
// Return the maximum number of additional elements that can be selected.
int searchLIS(const vector<int> &nums, int i, int previous)
{
    // No elements remain, so this branch cannot add to the subsequence.
    if (i == static_cast<int>(nums.size()))
    {
        return 0;
    }

    // Option 1: skip nums[i] and keep the same last chosen index.
    int best = searchLIS(nums, i + 1, previous);

    // Option 2: take nums[i] if it keeps the subsequence strictly increasing.
    // The first condition also prevents accessing nums[-1]. Equal values
    // cannot extend a strictly increasing subsequence.
    if (previous == -1 || nums[i] > nums[previous])
    {
        int take = 1 + searchLIS(nums, i + 1, i);
        best = max(best, take);
    }
    return best;
}

// Return the LIS length without constructing the actual subsequence.
// Worst-case time: O(2^n), since each element can create two branches.
// Auxiliary space: O(n) for the recursion stack. No results are memoized.
int lisBruteForce(const vector<int> &nums)
{
    // Begin at index 0 with no previously selected element.
    return searchLIS(nums, 0, -1);
}
