/*
    Algorithm: MEX / Minimal Excluded
    Author: Garzzza7
    Source: the Internet
    Description:
    Status:
    Complexity: O(n)
    Remarks: There is a variant of it with unordered_map which does not require allocating a whole
    block of memory, it should also be added here one day
*/
#include <vector>
using namespace std;

template <typename T = int>
T mex(const vector<T> &vec) {
    vector<char> f(vec.size() + 1, false);
    for (const auto &v : vec) {
        if (v <= (T) (vec.size())) { f[v] = true; }
    }
    T res = 0;
    while (f[res]) {
        res++;
    }
    return res;
}
