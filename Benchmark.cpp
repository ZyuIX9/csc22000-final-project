// Generate inputs and compare algorithm runtimes using repeated measurements.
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

// A pointer to any algorithm that accepts a read-only vector and returns a length.
using Algorithm = int (*)(const vector<int> &);

// Consume each measured result so the computation has an observable use.
// Updating this value adds a small amount of overhead to each timed call.
volatile unsigned long long checksum = 0;

// Return {median microseconds per call, calls per batch}.
// The median is taken over five batch averages, rather than five individual calls.
pair<double, int> measure(Algorithm fn, const vector<int> &a)
{
    // steady_clock is suitable for measuring elapsed time because it is monotonic.
    using Clock = chrono::steady_clock;
    fn(a); // Warm-up call; the timed batches begin below.
    int repeats = 1;

    // The lambda captures fn, a, and the local timing context by reference.
    // It returns the total elapsed time for r calls, in microseconds.
    auto batch = [&](int r)
    {
        auto start = Clock::now();
        for (int i = 0; i < r; i++)
            checksum += static_cast<unsigned>(fn(a));
        auto finish = Clock::now();
        return chrono::duration<double, micro>(finish - start).count();
    };

    // Double the batch size until a calibration batch takes at least 1.5 ms
    // or the count reaches 32768. Batching reduces the effect of clock noise.
    while (repeats < 32768 && batch(repeats) < 1500.0)
        repeats *= 2;
    vector<double> samples;
    for (int i = 0; i < 5; i++)
        samples.push_back(batch(repeats) / repeats);

    // After sorting five measurements, index 2 is the middle value.
    sort(samples.begin(), samples.end());
    return {samples[2], repeats};
}

// Build a deterministic test input for one size and distribution.
// The same seed reproduces the input within the same standard library setup.
vector<int> makeInput(int n, const string &distribution)
{
    vector<int> a(n);
    iota(a.begin(), a.end(), 0); // Start with the increasing sequence 0, 1, ..., n-1.
    mt19937 rng(42 + n);
    if (distribution == "decreasing")
    {
        reverse(a.begin(), a.end());
    }
    else if (distribution == "random")
    {
        // Shuffle distinct values into a random permutation.
        shuffle(a.begin(), a.end(), rng);
    }
    else if (distribution == "duplicates")
    {
        // A narrow value range creates many repeated values.
        uniform_int_distribution<int> values(-10, 10);
        for (int &x : a)
            x = values(rng);
    }
    // For "increasing", keep the original sequence produced by iota.
    return a;
}

void benchmark()
{
    // Small inputs allow a comparison with brute force; larger inputs show
    // how the polynomial-time methods scale.
    const vector<int> sizes = {8, 12, 16, 20, 22, 100, 500, 1000, 2000, 5000};
    const vector<string> distributions = {"increasing", "decreasing", "random", "duplicates"};
    const vector<pair<string, Algorithm>> methods = {
        {"brute_force", lisBruteForce}, {"dp", lisDP}, {"binary_search", lisBinarySearch}};

    // Each CSV row describes one algorithm on one generated input.
    cout << "distribution,n,subsequence_length,algorithm,repetitions_per_batch,median_us\n";
    cout << fixed << setprecision(6);
    for (const string &distribution : distributions)
    {
        for (int n : sizes)
        {
            vector<int> a = makeInput(n, distribution);

            // Check agreement before timing. Here DP supplies the reference
            // answer; the independent small-input oracle is used in runTests().
            int expected = lisDP(a);
            check(a, expected, n <= 22);
            for (const auto &method : methods)
            {
                // Brute force has exponential worst-case running time.
                // Record a skipped measurement as NA, rather than as zero time.
                if (method.first == "brute_force" && n > 22)
                {
                    cout << distribution << ',' << n << ',' << expected << ','
                         << method.first << ",0,NA\n";
                    continue;
                }
                auto result = measure(method.second, a);
                cout << distribution << ',' << n << ',' << expected << ','
                     << method.first << ',' << result.second << ',' << result.first << '\n';
            }

            // Measure the LDS extension on the same input. Its output is a
            // decreasing subsequence length and need not equal the LIS result.
            int ldsLength = ldsDP(a);
            auto ldsResult = measure(ldsDP, a);

            cout << distribution << ',' << n << ',' << ldsLength << ','
                 << "lds_dp" << ',' << ldsResult.second << ','
                 << ldsResult.first << '\n';
        }
    }
}
