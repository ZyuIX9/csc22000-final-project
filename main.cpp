// Program entry point: select a demonstration, correctness tests, or benchmarks.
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

int main(int argc, char *argv[])
{
    try
    {
        // argv[1] is the first argument after the program name.
        // If no argument is supplied, run the demonstration.
        string mode = argc > 1 ? argv[1] : "demo";
        if (mode == "test")
        {
            // Verify the algorithms against known answers and an independent oracle.
            runTests();
        }
        else if (mode == "benchmark")
        {
            // Output CSV data that can be redirected to a file for analysis.
            benchmark();
        }
        else if (mode == "demo")
        {
            // All three LIS methods should return 4 for this example.
            // The LDS length is also 4, although it describes a decreasing sequence.
            vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
            cout << "Input: ";
            for (int x : nums)
                cout << x << ' ';
            cout << "\nBrute force: " << lisBruteForce(nums)
                 << "\nDP: " << lisDP(nums)
                 << "\nGreedy + binary search: " << lisBinarySearch(nums) << '\n';
            cout << "LDS (DP): " << ldsDP(nums) << '\n';
        }
        else
        {
            // Reject an unknown mode and report an unsuccessful exit status.
            cerr << "Usage: ./lis [demo|test|benchmark]\n";
            return 1;
        }
    }
    catch (const exception &e)
    {
        // Display test failures or other standard exceptions without terminating
        // silently. A nonzero exit status also lets scripts detect the failure.
        cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
