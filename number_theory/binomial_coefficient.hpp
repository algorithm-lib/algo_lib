/*
    Algorithm: Binomial Coefficient in various forms
    Author: Garzzza7
    Source:
    Description:
    Status: Used many times
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <vector>
using namespace std;

template <typename T = int>
T rec_bin_coeff(const T &n, const T &k) {
    if (k == 1) { return n; }
    if (n == k or k == 0) { return 1; }
    return rec_bin_coeff(n - 1, k - 1) + rec_bin_coeff(n - 1, k);
}

template <typename T = int>
T mult_bin_coeff(const T &n, const T &k) {
    T res = 1, kk = min(k, n - k);
    for (int i = 1; i <= kk; i++) {
        res *= n + 1 - i;
        res /= i;
    }
    return res;
}

template <typename T = int>
T mod_mult_bin_coeff(const T &n, const T &k, const T &mod) {
    T res = 1, kk = min(k, n - k);
    auto mod_binpow = [&](T a, T b) -> T {
        T tot = 1ll;
        while (b) {
            if (b & 1) tot = tot * a % mod;
            a = a * a % mod;
            b >>= 1;
        }
        return tot;
    };
    for (int i = 1; i <= kk; i++) {
        res *= (n + 1 - i) % mod;
        res %= mod;
        res *= mod_binpow(i, mod - 2);
        res %= mod;
    }
    return res % mod;
}

template <typename T = int>
vector<vector<T>> mod_bin_coeff(const T &n, const T &mod) {
    vector binom(n + 1, vector<T>(n + 1));
    binom[0][0] = 1;
    for (T i = 1; i <= n; i++) {
        binom[i][0] = 1;
        for (T j = 1; j <= i; j++) {
            binom[i][j] = (binom[i - 1][j - 1] + binom[i - 1][j]) % mod;
        }
    }
    return binom;
}
