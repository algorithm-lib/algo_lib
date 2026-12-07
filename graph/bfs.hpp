/*
    Algorithm: BFS
    Author: Garzzza7
    Source: too common to point out
    Description:
    Status: Used many times
    Complexity:
    Remarks:
*/
#include <queue>
#include <vector>
using namespace std;

template <typename T = int>
void iterative_bfs(const T vertex, const vector<vector<T>> &adj) {
    vector<char> vis(adj.size(), false);
    queue<T> que;
    que.push(vertex);
    while (not que.empty()) {
        const auto current = que.front();
        que.pop();
        for (const auto &v : adj[current])
            if (not vis[v]) {
                vis[v] = true;
                que.push(v);
            }
    }
}

template <typename T = int>
void bfs(const T vertex, vector<vector<T>> &adj, vector<char> &vis, queue<T> que) {
    if (vis[vertex]) { return; }
    vis[vertex] = true;
    for (const auto &v : adj[vertex]) {
        que.push(v);
    }
    while (not que.empty()) {
        bfs(que.front(), adj, vis, que);
        que.pop();
    }
}
