/*
    Algorithm: Shortest path in a DAG
    Author: Garzzza7
    Source: Cormen afaik
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <vector>
using namespace std;

template <typename T = int>
vector<T> dag_shortest_path(const T &s, const vector<vector<pair<T, T>>> &adj,
                            vector<T> &path = {}) {
    vector<T> topo = [&](void) -> vector<T> {
        size_t n = adj.size();
        vector<T> res;
        res.reserve(n);
        vector<char> visited(n, false);
        auto dfs = [&](const auto &self, const T &ver) -> void {
            visited[ver] = true;
            for (const auto &v : adj[ver]) {
                if (not visited[v.first]) { self(self, v.first); }
            }
            res.push_back(ver);
        };
        dfs(dfs, s);
        return res;
    }();
    int n = (int) topo.size();
    vector<T> dist(n + 1, 1 << 30);
    dist[topo.back()] = 0;
    for (int i = n - 1; i >= 0; i--) {
        const auto &u = topo[i];
        for (const auto &ver : adj[u]) {
            const auto &v = ver.first;
            const auto &w = ver.second;
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                path[v] = u;
            }
        }
    }
    return dist;
}

template <typename T = int>
vector<T> shortest_path(T start, T target, vector<T> &path) {
    vector<T> sp;
    for (int i = target; i != -1; i = path[i]) {
        sp.push_back(i);
    }

    reverse(sp.begin(), sp.end());
    return sp;
}
