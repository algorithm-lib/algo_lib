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

// FIXME: tests pass but the algorithm is significantly slower than the rest , investigate

template <typename T = int>
void quick_sort(vector<T> &vec, int l, int r) {
    if (r - l <= 1) { return; }
    random_device rd;
    mt19937_64 gen(rd());
    uniform_int_distribution<> distrib(l, r);
    int x = vec[distrib(gen)];
    int l_iter = l, r_iter = r;
    for (int i = l; i <= r; i++) {
        if (vec[i] < x) {
            swap(vec[i], vec[l_iter]);
            l_iter++;
        }
    }

    for (int i = r; i >= l_iter; i--) {
        if (vec[i] > x) {
            swap(vec[i], vec[r_iter]);
            r_iter--;
        }
    }
    quick_sort(vec, l, l_iter);
    quick_sort(vec, r_iter, r);
}
