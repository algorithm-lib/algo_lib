/*
    Algorithm: Find / Detect cycles in a directed graph
    Author: Garzzza7
    Source: common knowledge
    Description:
    Status: the map version was used here: https://atcoder.jp/contests/abc285/tasks/abc285_d
    Complexity:
    Remarks: returns cycle where the first and last element are the same
*/
#include <map>
#include <vector>
using namespace std;

template <typename T = int>
vector<vector<T>> find_cycles_directed(const vector<vector<T>> &adj) {
    enum class COLOR : char { WHITE = 0, GREY = 1, BLACK = 2 };
    size_t n = adj.size();
    vector<COLOR> color(n, COLOR::WHITE);
    vector<T> parent(n, -1);
    vector<vector<T>> cycles;
    auto dfs = [&](const auto &self, const T &ver) -> void {
        color[ver] = COLOR::GREY;
        for (const auto &v : adj[ver]) {
            if (color[v] == COLOR::WHITE) {
                parent[v] = ver;
                self(self, v);
            } else if (color[v] == COLOR::GREY) {
                vector<T> cycle;
                cycle.push_back(v);
                auto cur{ver};
                while (cur != v) {
                    cycle.push_back(cur);
                    cur = parent[cur];
                }
                cycle.push_back(v);
                reverse(cycle.begin(), cycle.end());
                cycles.push_back(move(cycle));
            }
        }
        color[ver] = COLOR::BLACK;
    };
    for (T i = 0; i < n; i++) {
        if (color[i] == COLOR::WHITE) { dfs(dfs, i); }
    }
    return cycles;
}

template <typename T = int>
bool has_directed_cycle(const map<T, vector<T>> &adj) {
    enum class COLOR : char { WHITE = 0, GREY = 1, BLACK = 2 };
    map<T, COLOR> color;
    map<T, T> parent;
    for (const auto &[f, s] : adj) {
        color[f] = COLOR::WHITE;
        for (const auto &v : s) {
            color[v] = COLOR::WHITE;
        }
    }
    auto dfs = [&](const auto &self, const T &ver) -> bool {
        color[ver] = COLOR::GREY;
        auto it = adj.find(ver);
        if (it != adj.end()) {
            for (const auto &v : it->second) {
                if (color[v] == COLOR::WHITE) {
                    parent[v] = ver;
                    if (self(self, v)) { return true; }
                } else if (color[v] == COLOR::GREY) {
                    return true;
                }
            }
        }
        color[ver] = COLOR::BLACK;
        return false;
    };
    for (const auto &[f, s] : adj) {
        if (color[f] == COLOR::WHITE) {
            if (dfs(dfs, f)) { return true; }
        }
    }
    return false;
}

template <typename T = int>
bool has_directed_cycle(const vector<vector<T>> &adj) {
    enum class COLOR : char { WHITE = 0, GREY = 1, BLACK = 2 };
    size_t n = adj.size() + 1;
    vector<COLOR> color(n, COLOR::WHITE);
    vector<T> parent(n, -1);
    auto dfs = [&](const auto &self, const T &ver) -> bool {
        color[ver] = COLOR::GREY;
        for (const auto &v : adj[ver]) {
            if (color[v] == COLOR::WHITE) {
                parent[v] = ver;
                if (self(self, v)) { return true; }
            } else if (color[v] == COLOR::GREY) {
                return true;
            }
        }
        color[ver] = COLOR::BLACK;
        return false;
    };
    for (T i = 0; i < n; i++) {
        if (color[i] == COLOR::WHITE) {
            if (dfs(dfs, i)) { return true; }
        }
    }
    return false;
}
