/*
    Algorithm: Kosaraju / SCC
    Author: Garzzza7
    Source: Cormen
    Description: Find strongly connected components of a graph
    Status: Tested on: https://judge.yosupo.jp/problem/scc
                       https://atcoder.jp/contests/practice2/tasks/practice2_g
                       https://codeforces.com/problemset/problem/427/C
    Complexity:
    Remarks:
*/
#include <map>
#include <stack>
#include <vector>
using namespace std;

template <typename T = int>
struct kosaraju {
   private:
    T _size;
    vector<vector<T>> _adj, _rev_adj;
    stack<T> _out;
    vector<char> _vis;
    int _cnt_components{0};
    map<T, vector<T>> _scc;

    inline void _dfs1(const T &v) {
        _vis[v] = true;
        for (const auto &vv : _adj[v]) {
            if (not _vis[vv]) { _dfs1(vv); }
        }
        _out.push(v);
    }

    inline void _dfs2(const T &v) {
        _scc[_cnt_components].push_back(v);
        _vis[v] = true;
        for (const auto &vv : _rev_adj[v]) {
            if (not _vis[vv]) { _dfs2(vv); }
        }
    }

   public:
    kosaraju(const T &n)
        : _size(n),
          _adj(vector<vector<T>>(n, vector<T>())),
          _rev_adj(vector<vector<T>>(n, vector<T>())) {
        _vis = vector<char>(n, false);
    }

    void add_edge(const T &a, const T &b) {
        _adj[a].push_back(b);
        _rev_adj[b].push_back(a);
    }

    void calc_scc(void) {
        for (int i = 0; i < _size; i++) {
            if (not _vis[i]) _dfs1(i);
        }
        for (auto &&v : _vis) {
            v = false;
        }
        while (not _out.empty()) {
            T v = _out.top();
            _out.pop();
            if (not _vis[v]) {
                _dfs2(v);
                _cnt_components++;
            }
        }
    }

    const map<T, vector<T>> &scc(void) {
        return _scc;
    }
};
