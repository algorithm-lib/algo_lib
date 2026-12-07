/*
    Algorithm: Rolling Hash
    Author: Garzzza7
    Source: the Internet
    Description: hash a string in order to make checking substring easier
    Status: Used it a few times
    Complexity:
    Remarks: sometimes I have to switch the prime to 16777619
*/
#include <string>
#include <vector>
using namespace std;

// TODO: turn it into a class

constexpr long long mod = 1000000007, prime = 7919;

long long mod_binpow(long long a, long long b) {
    long long res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

long long query_hash(const vector<long long> &hash, int l, int r) {
    return ((hash[r] - hash[l] * mod_binpow(prime, r - l)) % mod + mod) % mod;
}

vector<long long> rolling_hash(const string &s) {
    size_t n = s.size();
    vector<long long> res(n + 1, 0);
    for (size_t i = 0; i < n; i++) {
        res[i + 1] = res[i] * prime % mod + (s[i] - 'a' + 1);
    }
    return res;
}
