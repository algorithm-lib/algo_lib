/*
    Algorithm: Edmonds-Karp maxflow
    Author: Garzzza7
    Source: Cormen + the Internet
    Description: classical maxflow
    Status: Untested but seems to work
    Complexity: O(|V||E|^2) , not sure tho
    Remarks: I added a struct version as well in order to extend it in the future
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

// This was added in order to be extended in the future while maintaining copy-pastiability
// TODO: extend it in the future
template <typename T = int>
struct edmonds_karp {
   private:
    size_t _size;
    vector<vector<size_t>> _adj;
    vector<vector<T>> _cap;

   public:
    edmonds_karp(size_t n)
        : _size(n) {
        _adj.assign(n, vector<size_t>());
        _cap.assign(n, vector<T>(n, 0));
    }
    void add_edge(size_t a, size_t b, T w) {
        _adj[a].push_back(b);
        _adj[b].push_back(a);
        _cap[a][b] = w;
        _cap[b][a] = 0;
    }
    T maxflow(T s, T t) {
        T maxflow = 0, best = 0;
        vector<T> path(_size);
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
                for (const auto &next : _adj[curr])
                    if (path[next] == -1 and _cap[curr][next]) {
                        path[next] = curr;
                        T best = min(flow, _cap[curr][next]);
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
                _cap[prev][curr] -= best;
                _cap[curr][prev] += best;
                curr = prev;
            }
            best = bfs(s, t);
        }
        return maxflow;
    }
};
