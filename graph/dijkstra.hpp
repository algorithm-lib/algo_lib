/*
    Algorithm: Dijkstra single source shortest path
    Author: Garzzza7
    Source: wikipedia + the Internet + Cormen
    Description: Shortest path from the given vertex to any other
    Status: Tested on: https://judge.yosupo.jp/problem/shortest_path
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <vector>
using namespace std;

template <typename T = long long, typename RT = unsigned long long>
vector<RT> dijkstra(const T &s, vector<vector<pair<T, T>>> &adj, vector<T> &path) {
    size_t n = adj.size();
    vector<char> vis(n + 1, false);
    vector<RT> dist(n + 1, numeric_limits<RT>::max());
    priority_queue<pair<T, T>, vector<pair<T, T>>, greater<>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (not pq.empty()) {
        T a = pq.top().second;
        pq.pop();
        if (vis[a]) { continue; }
        vis[a] = true;
        for (const auto &v : adj[a]) {
            const auto &b = v.first;
            const auto &w = v.second;
            if (dist[a] + w < dist[b]) {
                dist[b] = dist[a] + w;
                path[b] = a;
                pq.push({dist[b], b});
            }
        }
    }
    return dist;
}

template <typename T = int>
vector<T> shortest_path(const T &s, const T &t, const vector<T> &path) {
    vector<T> sp;
    for (T i = t; i != s; i = path[i]) {
        sp.push_back(i);
    }
    sp.push_back(s);
    reverse(sp.begin(), sp.end());
    return sp;
}