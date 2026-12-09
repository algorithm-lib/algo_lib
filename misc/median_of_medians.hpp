/*
    Algorithm: Blum-Floyd-Pratt-Rivest-Tarjan / Median of medians
    Author: Garzzza7
    Source: Cormen
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <vector>
using namespace std;

template <typename T = int>
T median_of_medians(const vector<T> &vec) {
    size_t n = vec.size();
    if (n <= 5) {
        vector<T> ret = vec;
        sort(ret.begin(), ret.end());
        return ret[n / 2];
    }
    vector<T> medians;
    medians.reserve((n + 4) / 5);
    for (size_t i = 0; i < n; i += 5) {
        size_t end = min(i + 5UL, n);
        vector<T> tmp(vec.begin() + i, vec.begin() + end);
        sort(tmp.begin(), tmp.end());
        medians.push_back(tmp[tmp.size() / 2]);
    }
    return median_of_medians(medians);
}
