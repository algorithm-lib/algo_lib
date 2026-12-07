/*
    Algorithm: Euler Tour of a tree
    Author: Garzzza7
    Source: Cormen afaik + the Internet
    Description:
    Status: Used in LCA
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
vector<T> euler_tour(const vector<vector<T>> &adj, T root = 0) {
    size_t n = adj.size();
    vector<T> euler;
    vector<char> vis(n, false);
    auto dfs = [&](const auto &self, int v) -> void {
        vis[v] = true;
        euler.push_back(v);
        for (const auto &ver : adj[v]) {
            if (not vis[ver]) { self(self, ver); }
        }
        euler.push_back(v);
    };
    dfs(dfs, root);
    return euler;
}
