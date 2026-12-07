/*
    Algorithm: Kahn / Topological sorting by BFS
    Author: Garzzza7
    Source: wikipedia + the Internet
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#include <queue>
#include <vector>
using namespace std;

template <typename T = int>
vector<T> kahn(const vector<vector<T>> &adj) {
    size_t n = adj.size();
    vector<int> in(n + 1, 0);
    vector<T> res;
    for (const auto &vv : adj) {
        for (const auto &v : vv) {
            in[v]++;
        }
    }
    queue<T> q;
    for (size_t i = 0; i < n; i++) {
        if (in[i] == 0) { q.push(i); }
    }
    while (not q.empty()) {
        auto curr = q.front();
        q.pop();
        res.push_back(curr);
        for (const auto &v : adj[curr]) {
            in[v]--;
            if (in[v] == 0) { q.push(v); }
        }
    }
    return res;
}