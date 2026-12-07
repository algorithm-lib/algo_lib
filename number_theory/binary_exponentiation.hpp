/*
    Algorithm: Fast Exponentiation
    Author: Garzzza7
    Source: common knowledge
    Description:
    Status: Tested and used in matrix
    Complexity:
    Remarks:
*/
long long mod_binpow(long long a, long long b, long long mod) {
    long long res = 1LL;
    a %= mod;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

long long binpow(long long a, long long b) {
    long long res = 1LL;
    while (b > 0) {
        if (b & 1) res = res * a;
        a = a * a;
        b >>= 1;
    }
    return res;
}
