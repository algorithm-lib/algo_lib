/*
    Algorithm: Kruscal / Spanning Tree
    Author: Garzzza7
    Source: wikipedia + Cormen
    Description:
    Status: Tested on: https://judge.yosupo.jp/problem/minimum_spanning_tree
    Complexity:
    Remarks: parents and ranks are reset to default at each calculation of MST to prevent mixing
    results after multiple calls
*/
#include <algorithm>
#include <tuple>
#include <vector>
using namespace std;

template <typename T = int>
struct kruscal {
    using edge = tuple<int, int, T>;

   private:
    vector<edge> _edges;
    vector<int> _par, _r;
    inline int _find(int v) {
        if (v == _par[v]) return v;
        return _par[v] = _find(_par[v]);
    }
    void _unite(int a, int b) {
        a = _find(a), b = _find(b);
        if (a != b) {
            if (_r[a] < _r[b]) swap(a, b);
            _par[b] = a;
            _r[a] += _r[a] == _r[b];
        }
    }

   public:
    kruscal(int n)
        : _par(n),
          _r(n, 0) {
    }
    void add_edge(int u, int v, const T &w) {
        _edges.push_back({u, v, w});
    }
    vector<edge> calc_mst(void) {
        for (int i = 0; i < _par.size(); i++) {
            _par[i] = i;
            _r[i] = 0;
        }
        vector<edge> mst;
        sort(_edges.begin(), _edges.end(),
             [](const edge &l, const edge &r) { return get<2>(l) < get<2>(r); });
        for (const auto &[u, v, w] : _edges) {
            if (_find(u) != _find(v)) {
                mst.push_back({u, v, w});
                _unite(u, v);
            }
        }
        return mst;
    }
};
