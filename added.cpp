// added.cpp
#include "added.h"
#include <algorithm>
#include <cmath>
#include <vector>

// Sum of absolute deviations from the (lower) median for sorted subarray [L..R]
static double sumAbsToMedian(const float* a, int L, int R) {
    int m = (L + R) / 2;       // lower median index
    double med = a[m];
    double s = 0.0;
    for (int i = L; i <= R; ++i) s += std::fabs(a[i] - med);
    return s;
}

int computeLowClusterCardinality(float* numbers, int n) {
    if (n < 2) return 1; // main() also guards  safe default

    // Work on a sorted copy (keeps caller data intact)
    std::vector<float> xs(numbers, numbers + n);
    std::sort(xs.begin(), xs.end());

    double bestCost = 1e300;
    int bestK = 1; // size of low cluster (1..n-1)

    // Try every cut: low = [0..k-1], high = [k..n-1]
    for (int k = 1; k <= n - 1; ++k) {
        double lowCost  = sumAbsToMedian(xs.data(), 0,   k - 1);
        double highCost = sumAbsToMedian(xs.data(), k,   n - 1);
        double total    = lowCost + highCost;
        if (total < bestCost || (total == bestCost && k < bestK)) {
            bestCost = total;
            bestK = k;
        }
    }
    return bestK;
}

