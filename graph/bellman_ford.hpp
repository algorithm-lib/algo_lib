/*
    Algorithm: Bellman-Ford
    Author: Garzzza7
    Source: Cormen + the Internet
    Description: return true if there is a negative cycle
    Status: Used a few times
    Complexity:
    Remarks: if there is a cycle then shortest_path runs indefinitely for those that need to hear it
*/
#include <algorithm>
#include <cstdint>
#include <vector>
using namespace std;

template <typename T = int>
bool bellman_ford(T start, vector<tuple<T, T, T>> &edges, vector<T> &dist, vector<T> &path) {
    constexpr T INF = 1 << 30;
    for (auto &&v : dist) {
        v = INF;
    }
    dist[start] = 0;
    for (size_t i = 0; i < dist.size(); i++) {
        bool done = false;
        for (const auto &edge : edges) {
            const auto &a = get<0>(edge);
            const auto &b = get<1>(edge);
            const auto &w = get<2>(edge);
            if (dist[a] < INF) {
                if (dist[b] > dist[a] + w) {
                    dist[b] = dist[a] + w;
                    done = true;
                    path[b] = a;
                }
            }
        }
        if (not done) { return false; }
    }

    bool neg_cycle = false;
    for (const auto &edge : edges) {
        const auto &a = get<0>(edge);
        const auto &b = get<1>(edge);
        const auto &w = get<2>(edge);
        if ((dist[a] + w) < dist[b]) {
            neg_cycle = true;
            break;
        }
    }
    if (neg_cycle) { return true; }
    return false;
}

template <typename T = int>
vector<T> shortest_path(T start, T target, vector<T> &paths) {
    vector<T> sp;
    for (T cur = target; cur != -1; cur = paths[cur]) {
        sp.push_back(cur);
    }
    reverse(sp.begin(), sp.end());
    return sp;
}
