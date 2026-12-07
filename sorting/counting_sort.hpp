/*
    Algorithm: Counting sort
    Author: Garzzza7
    Source: Cormen
    Description:
    Status:
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <vector>
using namespace std;

template <typename T = int>
vector<T> cnt_sort(const vector<T> &vec) {
    size_t n = vec.size();
    vector<unsigned int> cnt(*max_element(vec.begin(), vec.end()) + 1, 0);
    vector<T> res(n);
    for (const auto &v : vec) {
        cnt[v]++;
    }
    for (size_t i = 1; i < cnt.size(); i++) {
        cnt[i] += cnt[i - 1];
    }
    for (const auto &v : vec) {
        res[cnt[v] - 1] = v;
        cnt[v]--;
    }
    return res;
}
