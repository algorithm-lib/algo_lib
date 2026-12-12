/*
    Algorithm: Binary Search
    Author: Garzzza7
    Source: common knowledge
    Description:
    Status:
    Complexity: O(logn)
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T>
bool bin_search(const T &t, const vector<T> &vec) {
    size_t l = 0UL, r = vec.size();
    while (l < r) {
        size_t mid = l + (r - l) / 2;
        if (vec[mid] == t) { return true; }
        if (vec[mid] < t) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return false;
}
