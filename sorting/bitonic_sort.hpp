/*
    Algorithm: Bitonic sort
    Author: Garzzza7
    Source: wikipedia
    Description:
    Status: somehow tested
    Complexity:
    Remarks:
*/
#include <limits>
#include <vector>
using namespace std;

template <typename T = int>
void bitonic_sort(vector<T> &vec) {
    size_t n = vec.size();
    if (n <= 1) return;
    size_t m = 1;
    while (m < n) {
        m <<= 1;
    }
    vector<T> tmp(m, numeric_limits<T>::max());
    for (size_t i = 0; i < n; i++) {
        tmp[i] = vec[i];
    }
    for (size_t k = 2; k <= m; k *= 2) {
        for (size_t j = k / 2; j > 0; j /= 2) {
            for (size_t i = 0; i < m; ++i) {
                size_t ij = i ^ j;
                if (ij > i) {
                    bool ascending = (i & k) == 0;
                    if ((ascending and tmp[i] > tmp[ij]) or (not ascending and tmp[i] < tmp[ij])) {
                        swap(tmp[i], tmp[ij]);
                    }
                }
            }
        }
        if (k == m) { break; }
    }
    for (size_t i = 0; i < n; i++) {
        vec[i] = tmp[i];
    }
}
