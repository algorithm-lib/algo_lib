/*
    Algorithm: Discrete Logarithm
    Author: Jan
    Source:
    Description:
    Status: Untested but seems fine
    Complexity: O(sqrt(m))
    Remarks:
*/
#include <cmath>
#include <unordered_map>
using namespace std;

long long discrete_log(long long a, long long b, long long m) {
    long long n = (long long) sqrt(m - 1);
    if (n * n < m - 1) n++;
    unordered_map<long long, long long> lut;
    long long e = 1;
    for (long long i = 0; i < n; i++) {
        lut.emplace(e, i);
        e = e * b % m;
    }
    auto fast_pow = [](long long a, long long b, long long mod) -> long long {
        long long res = 1LL;
        a %= mod;
        while (b) {
            if (b & 1) res = res * a % mod;
            a = a * a % mod;
            b >>= 1;
        }
        return res;
    };
    auto inverse = [&fast_pow](long long a, long long mod) -> long long {
        return fast_pow(a, mod - 2, mod);
    };
    long long v = inverse(e, m);
    e = a;
    for (long long i = 0; i < n; i++) {
        auto it = lut.find(e);
        if (it != lut.end()) return it->second + i * n;
        e = e * v % m;
    }
    // This should never happen if input conditions are met.
    return -1;
}
