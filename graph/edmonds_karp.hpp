/*
    Algorithm: Edmonds-Karp maxflow
    Author: Garzzza7
    Source: Cormen + the Internet
    Description: classical maxflow
    Status:
    Complexity:
    Remarks:
*/
#include <queue>
#include <vector>
using namespace std;

template <typename T = int>
T maxflow(T s, T t, vector<vector<T>> &adj, vector<vector<T>> &cap) {
    T maxflow = 0, best = 0;
    vector<T> path(adj.size());
    auto bfs = [&](T s, T t) -> T {
        for (auto &&v : path) {
            v = -1;
        }
        path[s] = -2137;
        queue<pair<T, T>> q;
        q.push({s, 1 << 30});
        while (not q.empty()) {
            auto curr = q.front().first;
            auto flow = q.front().second;
            q.pop();
            for (const auto &next : adj[curr])
                if (path[next] == -1 and cap[curr][next]) {
                    path[next] = curr;
                    T best = min(flow, cap[curr][next]);
                    if (next == t) { return best; }
                    q.push({next, best});
                }
        }
        return 0;
    };
    best = bfs(s, t);
    while (best) {
        maxflow += best;
        T curr = t;
        while (curr != s) {
            T prev = path[curr];
            cap[prev][curr] -= best;
            cap[curr][prev] += best;
            curr = prev;
        }
        best = bfs(s, t);
    }
    return maxflow;
}
