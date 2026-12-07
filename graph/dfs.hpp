/*
    Algorithm: DFS
    Author: Garzzza7
    Source: too common to point out
    Description:
    Status: Used many times
    Complexity:
    Remarks:
*/
#include <stack>
#include <vector>
using namespace std;

/*
auto dfs = [&](const auto &self, int ver) -> void {
    vis[ver] = true;
    for (const auto &v : adj[ver]) {
        if (not vis[v]) { self(self, v); }
    }
};
*/

template <typename T = int>
void dfs(T vertex, vector<vector<T>> &adj, vector<char> &vis) {
    vis[vertex] = true;
    for (const auto &v : adj[vertex]) {
        if (not vis[v]) { dfs(v, adj, vis); }
    }
}

template <typename T = int>
void iterative_dfs(T vertex, vector<vector<T>> &adj, vector<char> &vis) {
    for (auto &&v : vis) {
        v = false;
    }
    stack<T> stack;
    vis[vertex] = true;
    stack.push(vertex);
    while (not stack.empty()) {
        T curr{stack.top()};
        stack.pop();
        for (int i = (int) adj[curr].size() - 1; i >= 0; i--) {
            auto &v{adj[curr][i]};
            if (not vis[v]) {
                vis[v] = true;
                stack.push(v);
            }
        }
    }
}
