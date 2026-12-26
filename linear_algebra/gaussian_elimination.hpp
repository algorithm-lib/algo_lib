/*
    Algorithm: Gaussian Elimination
    Author: Jan , modified by Garzzza7
    Source:
    Description:
    Status: Tested on: https://judge.yosupo.jp/problem/matrix_det
    Complexity:
    Remarks:
*/

#include <algorithm>
#include <vector>
using namespace std;

template <typename T = long long>
T gaussian_elimination(vector<vector<T>> mat, T mod = (T) 1000000007) {
    size_t n = mat.size();
    for (auto &&vv : mat) {
        for (auto &&v : vv) {
            v = (v % mod + mod) % mod;
        }
    }
    auto fast_pow = [](T a, T b, T mod) -> T {
        T res = 1;
        a %= mod;
        while (b) {
            if (b & 1) res = res * a % mod;
            a = a * a % mod;
            b >>= 1;
        }
        return res;
    };
    auto inverse = [&fast_pow](T a, T mod) -> T { return fast_pow(a, mod - 2, mod); };
    T det = 1;
    for (size_t i = 0; i < n; i++) {
        size_t pivot = i;
        while (pivot < n and mat[pivot][i] == 0) {
            pivot++;
        }
        if (pivot == n) { return 0; }
        if (pivot != i) {
            swap(mat[i], mat[pivot]);
            det = (mod - det) % mod;
        }
        det = det * mat[i][i] % mod;
        T inv = inverse(mat[i][i], mod);
        for (size_t j = i + 1; j < n; j++) {
            if (mat[j][i] == 0) { continue; }
            T fac = mat[j][i] * inv % mod;
            for (size_t k = i + 1; k < n; k++) {
                mat[j][k] = (mat[j][k] - mat[i][k] * fac % mod + mod) % mod;
            }
        }
    }
    return det;
}
