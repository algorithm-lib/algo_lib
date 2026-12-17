/*
    Algorithm: Segmented Sieve
    Author: Garzzza7
    Source: the Internet
    Description: sieve on a range from L to R
    Status: Solves it: https://www.spoj.com/problems/PRIME1
    Complexity:
    Remarks: For quering do it like this: sieve[i - L]
*/
#include <cmath>
#include <vector>
using namespace std;

template <typename T = int>
vector<char> segmented_sieve(const T &l, const T &r) {
    vector<T> primes;
    {
        auto lim = (T) sqrt(r);
        vector<char> not_prime(lim + 1, false);
        for (T i = 2; i <= lim; i++) {
            if (not not_prime[i]) {
                primes.push_back(i);
                for (T j = i * i; j <= lim; j += i) {
                    not_prime[j] = true;
                }
            }
        }
    }

    vector<char> is_prime(r - l + 1, true);
    for (const auto &p : primes) {
        for (T i = max(p * p, (l + p - 1) / p * p); i <= r; i += p) {
            is_prime[i - l] = false;
        }
    }
    if (l == 1) { is_prime[0] = false; }
    return is_prime;
}
