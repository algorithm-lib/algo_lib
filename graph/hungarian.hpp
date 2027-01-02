/*
    Algorithm: Hungarian
    Author: Jan
    Source:
    Description: Solves the assigment problem
    Status: Tested on: https://judge.yosupo.jp/submission/430125
    Complexity: O(n^3)
    Remarks: For now the matrix should be square , TODO: make it more generic
*/
#include <cstddef>
#include <limits>
#include <vector>
using namespace std;

template <typename T = int>
pair<T, vector<T>> hungarian(const vector<vector<T>> &mat) {
    const size_t n = mat.size(), m = mat[0].size();
    const T inf = numeric_limits<T>::max();
    vector<T> u(n + 1), v(n + 1), r(n + 1, n), way(n + 1), minv;
    vector<char> used;
    for (size_t iter = 0; iter < n; iter++) {
        size_t j0 = n;
        r[n] = iter;
        minv.assign(n + 1, inf);
        used.assign(n + 1, false);
        while (r[j0] != n) {
            used[j0] = true;
            T i0 = r[j0];
            T delta = inf;
            T j1;
            for (size_t j = 0; j < n; j++) {
                if (not used[j]) {
                    T cur = mat[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }
            for (size_t j = 0; j <= n; j++) {
                if (used[j]) {
                    u[r[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        }
        do {
            int j1 = way[j0];
            r[j0] = r[j1];
            j0 = j1;
        } while (j0 != n);
    }
    r.pop_back();
    vector<T> p(n);
    T tot = 0;
    for (size_t j = 0; j < n; j++) {
        p[r[j]] = j;
    }
    for (size_t i = 0; i < n; i++) {
        tot += mat[i][p[i]];
    }
    return {tot, p};
}
