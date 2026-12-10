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

// Return the length of the longest strictly increasing subsequence (LIS).
// dp[i] stores the best length among subsequences ending at index i.
// Time: O(n^2) because every earlier index is checked for each i.
// Auxiliary space: O(n) for the DP array.
int lisDP(const vector<int> &nums)
{
    int n = static_cast<int>(nums.size());
    if (n == 0)
        return 0;

    // Every single element forms a subsequence of length 1.
    vector<int> dp(n, 1);
    int best = 1;
    for (int i = 0; i < n; i++)
    {
        // Only earlier elements can appear before nums[i] in a subsequence.
        for (int j = 0; j < i; j++)
        {
            // A smaller earlier value allows nums[i] to extend its sequence.
            // Using < excludes equal values from an increasing step.
            if (nums[j] < nums[i])
            {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }

        // The overall LIS may end anywhere, not necessarily at the last index.
        best = max(best, dp[i]);
    }
    return best;
}
