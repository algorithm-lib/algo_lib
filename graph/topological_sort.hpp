/*
    Algorithm: Topological sorting
    Author: Garzzza7
    Source: Cormen
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <vector>
using namespace std;

template <typename T = int>
vector<T> topo_sort(const T &s, const vector<vector<T>> &adj) {
    size_t n = adj.size();
    vector<T> res;
    vector<char> vis(n + 1, false);
    auto dfs = [&](const auto &self, const T &ver) -> void {
        vis[ver] = true;
        for (const auto &v : adj[ver]) {
            if (not vis[v]) { self(self, v); }
        }
        res.push_back(ver);
    };
    dfs(dfs, s);
    reverse(res.begin(), res.end());
    return res;
}
