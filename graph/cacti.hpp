/*
    Algorithm: Check if graph is a cactus / has an even-lenght circle
    Author: Garzzza7
    Source: https://chaoxu.prof/posts/2014-03-08-even-cycle-in-a-simple-graph.html
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T>
bool has_even_cycle(const vector<vector<T>> &adj, T root = 1) {
    using u32 = unsigned int;
    size_t n = adj.size();
    vector<char> vis(n + 1, false);
    vector<u32> d(n + 1, 0ULL), cnt(n + 1, 0ULL);
    bool git = false;
    auto dfs = [&](const auto &self, T ver) -> void {
        vis[ver] = true;
        for (const auto &v : adj[ver]) {
            if (not vis[v]) {
                d[v] = d[ver] + 1;
                self(self, v);
            } else if (d[v] < d[ver]) {
                cnt[v]++;
                if ((d[ver] - d[v]) & 1) {
                    git = true;
                    return;
                }
            }
        }
    };
    dfs(dfs, root);
    return git;
}

template <typename T>
bool is_cactus(const vector<vector<T>> &adj, T root = 1) {
    using u32 = unsigned int;
    size_t n = adj.size();
    vector<char> vis(n + 1, false);
    vector<u32> d(n + 1, 0ULL), cnt(n + 1, 0ULL);
    bool git = true;
    auto dfs = [&](const auto &self, T ver) -> void {
        vis[ver] = true;
        for (const auto &v : adj[ver]) {
            if (not vis[v]) {
                d[v] = d[ver] + 1;
                self(self, v);
            } else if (d[v] < d[ver]) {
                cnt[v]++;
                if (cnt[v] > 1) {
                    git = false;
                    return;
                }
            }
        }
    };
    dfs(dfs, root);
    return git;
}
