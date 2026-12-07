/*
    Algorithm: Dsjoint set union with merging by rank
    Author: Garzzza7
    Source: the Internet , books
    Description:
    Status: Tested on: https://atcoder.jp/contests/practice2/tasks/practice2_a
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
struct dsu_rank {
   private:
    vector<T> _par, _r;

   public:
    dsu_rank(const T &n)
        : _par(vector<T>(n, 0)),
          _r(vector<T>(n, 0)) {
        for (T i = 0; i < n; i++) {
            _par[i] = i;
        }
    }

    void make_set(const T &v) {
        _par[v] = v;
        _r[v] = 0;
    }

    T find(const T &v) {
        if (v == _par[v]) return v;
        return _par[v] = find(_par[v]);
    }

    void unite(T a, T b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            if (_r[a] < _r[b]) { swap(a, b); }
            _par[b] = a;
            _r[a] += _r[a] == _r[b];
        }
    }

    bool is_same_set(const T &a, const T &b) {
        return find(a) == find(b);
    }

    T rank(const T &v) {
        return _r[find(v)];
    }
};
