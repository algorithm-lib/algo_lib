/*
    Algorithm: Quick sort
    Author: Garzzza7
    Source: Cormen
    Description:
    Status:
    Complexity: O(nlogn)
    Remarks:
*/
#include <random>
#include <vector>
using namespace std;

template <typename T = int>
void quick_sort(vector<T> &vec, int l, int r) {
    if (l >= r) return;
    static mt19937_64 gen(random_device{}());
    uniform_int_distribution<int> distrib(l, r);
    T x = vec[distrib(gen)];
    int l_iter = l, r_iter = r;
    for (int i = l; i <= r; i++) {
        if (vec[i] < x) { swap(vec[i], vec[l_iter++]); }
    }
    for (int i = r; i >= l_iter; i--) {
        if (vec[i] > x) { swap(vec[i], vec[r_iter--]); }
    }
    quick_sort(vec, l, l_iter - 1);
    quick_sort(vec, r_iter + 1, r);
}
