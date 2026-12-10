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

// Return the length of the longest strictly decreasing subsequence (LDS).
// dp[i] stores the best decreasing subsequence length ending at index i.
// This uses the same DP structure as LIS, with the comparison reversed.
// Time: O(n^2). Auxiliary space: O(n).
int ldsDP(const vector<int> &nums)
{
    int n = static_cast<int>(nums.size());
    if (n == 0)
        return 0;

    // A single element is a valid decreasing subsequence of length 1.
    vector<int> dp(n, 1);
    int best = 1;
    for (int i = 0; i < n; i++)
    {
        // Preserve the original order by considering only indices before i.
        for (int j = 0; j < i; j++)
        {
            // Append nums[i] only after a larger value. Equal values do not
            // extend a strictly decreasing subsequence.
            if (nums[j] > nums[i])
            {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }

        // The longest decreasing subsequence can end at any index.
        best = max(best, dp[i]);
    }
    return best;
}
