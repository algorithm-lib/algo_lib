/*
    Algorithm: Center of a tree
    Author: Garzzza7
    Source: the Internet
    Description:
    Status:
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
T center(const vector<vector<T>> &adj, T root = 1) {
    using u32 = unsigned int;
    size_t n = adj.size();
    T at = root, v1 = root, v2 = root;
    u32 bst = 1;
    vector<bool> vis(n + 1, false);
    auto dfs = [&](const auto &self, T ver, u32 cnt) -> void {
        if (cnt > bst) {
            bst = cnt;
            at = ver;
        }
        vis[ver] = true;
        for (const auto &v : adj[ver]) {
            if (not vis[v]) { self(self, v, cnt + 1); }
        }
    };
    dfs(dfs, root, 1);
    bst = 0;
    v2 = at;
    for (auto &&v : vis) {
        v = false;
    }
    dfs(dfs, at, 1);
    v1 = at;
    vector<T> diameter;
    auto walk = [&](const auto &self, T ver, vector<T> path) -> void {
        if (ver == v2) {
            diameter = move(path);
            return;
        }
        vis[ver] = true;
        for (const auto &v : adj[ver]) {
            if (not vis[v]) {
                auto tmp = path;
                tmp.push_back(v);
                self(self, v, tmp);
            }
        }
    };
    vector<T> path = {v1};
    for (auto &&v : vis) {
        v = false;
    }
    walk(walk, v1, path);
    auto bin_fl = [](T x, T y) -> T { return x / y - ((x ^ y) < 0 && x % y); };
    if (diameter.size() & 1) { return diameter[bin_fl(diameter.size(), 2)]; }
    return diameter[diameter.size() / 2];
}
