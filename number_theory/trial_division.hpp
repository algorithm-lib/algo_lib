/*
    Algorithm: Trial Division
    Author: Garzzza7
    Source: the Internet
    Description:
    Status: Used many times
    Complexity: O(sqrt(n))
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
vector<T> sep_factors(T n) {
    vector<T> res;
    for (T i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            res.push_back(i);
            while (n % i == 0) {
                n /= i;
            }
        }
    }
    if (n > 1) { res.push_back(n); }
    return res;
}

template <typename T = int>
size_t cnt_prime_factors(T n) {
    size_t res = 0;
    for (size_t i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            res++;
            while (n % i == 0) {
                n /= i;
            }
        }
    }
    res += n > 1;
    return res;
}

template <typename T = int>
vector<T> factorize(T n) {
    vector<T> res;
    for (T i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            res.push_back(i);
            n /= i;
        }
    }
    if (n > 1) { res.push_back(n); }
    return res;
}

template <typename T = int>
vector<T> factorize_blobs(T n) {
    vector<T> res;
    for (T i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            T cur = 1;
            while (n % i == 0) {
                n /= i;
                cur *= i;
            }
            res.push_back(cur);
        }
    }
    if (n > 1) { res.push_back(n); }
    return res;
}

template <typename T = int>
vector<T> factorize_all(T n) {
    vector<T> small, large;
    for (T i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            small.push_back(i);
            if (i * i != n) { large.push_back(n / i); }
        }
    }
    small.insert(small.end(), large.rbegin(), large.rend());
    return small;
}
