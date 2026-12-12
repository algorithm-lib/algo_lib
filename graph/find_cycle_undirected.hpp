/*
    Algorithm: Find / Detect cycles in an undirected graph
    Author: Garzzza7
    Source: common knowledge
    Description:
    Status: Used there: https://cses.fi/problemset/task/1669/
    Complexity:
    Remarks: returns cycle where the first and last element are the same
*/
#include <vector>
using namespace std;

template <typename T = int>
vector<T> find_cycles_undirected(const vector<vector<T>> &adj) {
    T n = (T) adj.size();
    vector<T> res, path;
    vector<char> vis(n + 1, false);
    auto dfs = [&](const auto &self, T ver, T par) -> bool {
        if (vis[ver]) {
            res.push_back(ver);
            for (int i = path.size() - 1; i >= 0; i--) {
                res.push_back(path[i]);
                if (path[i] == ver) { break; }
            }
            return true;
        }
        vis[ver] = true;
        path.push_back(ver);
        for (const auto &v : adj[ver]) {
            if (v != par) {
                if (self(self, v, ver)) { return true; }
            }
        }
        path.pop_back();
        return false;
    };
    for (T i = 1; i <= n; i++) {
        if (not vis[i]) {
            if (dfs(dfs, i, -1)) { return res; }
        }
    }
    return {};
}

template <typename T>
bool has_undirected_cycle(const vector<vector<T>> &adj) {
    T n = (T) adj.size();
    vector<char> vis(n + 1, false);
    auto dfs = [&](const auto &self, T ver, T par) -> bool {
        if (vis[ver]) { return true; }
        vis[ver] = true;
        for (const auto &v : adj[ver]) {
            if (v != par) {
                if (self(self, v, ver)) { return true; }
            }
        }
        return false;
    };
    for (T i = 1; i <= n; i++) {
        if (not vis[i]) {
            if (dfs(dfs, i, -1)) { return true; }
        }
    }
    return false;
}
