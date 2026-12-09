/*
    Algorithm: Parity of permutation
    Author: Garzzza7
    Source: http://en.wikipedia.org/wiki/Cycle_decomposition_%28group_theory%29
    Description: true if array's permutation is even
    Status: Used here: https://codeforces.com/problemset/problem/986/B
    Complexity:
    Remarks: the input array is copied so that it is not messed up later. Also this requires the
    parmutation to start from 0
*/
#include <vector>
using namespace std;

template <typename T = int>
bool parity(vector<T> vec) {
    int n = (int) vec.size();
    bool is_even = false;
    int neutral = -1;
    for (int i = 0; i < n; i++) {
        if (vec[i] != neutral) {
            is_even ^= 1;
            int curr = i;
            while (curr != neutral) {
                int next = vec[curr];
                vec[curr] = neutral;
                curr = next;
            }
        }
    }
    return is_even;
}
