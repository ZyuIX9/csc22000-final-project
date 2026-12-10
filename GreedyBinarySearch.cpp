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

// Return the LIS length using greedy tail updates and binary search.
// tails[k] is the smallest possible last value of an increasing subsequence
// of length k + 1 among the elements processed so far.
// tails stays sorted, but its values are NOT necessarily an actual subsequence.
// Worst-case time: O(n log n). Auxiliary space: O(n).
int lisBinarySearch(const vector<int> &nums)
{
    vector<int> tails;
    for (int x : nums)
    {
        // Find the first position whose tail is >= x (lower-bound search).
        // Search the half-open interval [left, right). If no such position
        // exists, left will equal tails.size().
        int left = 0;
        int right = static_cast<int>(tails.size());
        while (left < right)
        {
            int mid = left + (right - left) / 2;
            if (tails[mid] < x)
            {
                // This tail is too small; look for a replacement to its right.
                left = mid + 1;
            }
            else
            {
                // mid may be the first valid position, so keep it as a boundary.
                right = mid;
            }
        }
        if (left == static_cast<int>(tails.size()))
        {
            // x is larger than every current tail, so a longer LIS is possible.
            tails.push_back(x);
        }
        else
        {
            // Keep the smallest available tail for this subsequence length.
            // A smaller tail is easier to extend with later elements.
            // An equal value replaces a tail instead of increasing the length.
            tails[left] = x;
        }
    }

    // The number of attainable lengths is the LIS length; empty input gives 0.
    return static_cast<int>(tails.size());
}
