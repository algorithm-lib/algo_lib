/*
    Algorithm: Miller-Rabin primality test
    Author: Garzzza7
    Source: the Internet
    Description:
    Status: Tested on: https://judge.yosupo.jp/problem/primality_test
    Complexity:
    Remarks:
*/

template <typename T = unsigned long long>
bool miller_rabin(const T &n) {
    if (n < 2 or n % 6 % 4 != 1) { return (n | 1) == 3; }
    constexpr T early_primes[] = {2,  3,  5,  7,  11, 13, 17, 19, 23, 29, 31, 37, 41,
                                  43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
    for (const auto &p : early_primes) {
        if (n % p == 0) { return n == p; }
    }
    auto modmul = [](T a, T b, T mod) -> T {
        long long ret = a * b - mod * T(1.L / mod * a * b);
        return ret + mod * (ret < 0) - mod * (ret >= (long long) mod);
    };
    auto modpow = [&modmul](T a, T b, T mod) -> T {
        T ans{1};
        a %= mod;
        while (b) {
            if (b & 1) ans = modmul(ans, a, mod);
            a = modmul(a, a, mod);
            b >>= 1;
        }
        return ans;
    };
    constexpr T witness[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    T s = __builtin_ctzll(n - 1), d = n >> s;
    for (const auto &wit : witness) {
        T p = modpow(wit, d, n), i = s;
        while (p != 1 and p != n - 1 and wit % n and i--) {
            p = modmul(p, p, n);
        }
        if (p != n - 1 and i != s) { return false; }
    }
    return true;
}
