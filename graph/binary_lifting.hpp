/*
    Algorithm: Binary Lifting
    Author: Garzzza7
    Source: the Internet
    Description: log time queries for ancestry
    Status: Used but Untested
    Complexity:
    Remarks: Should be reworked
*/
#include <vector>
using namespace std;

// TODO: rework

void dfs(int parent, int vertex, vector<vector<int>> &adj, vector<vector<int>> &ancestors,
         vector<int> &depth, int &limit) {
    if (parent != vertex) {
        depth[vertex] = depth[parent] + 1;
        ancestors[vertex][0] = parent;
    }
    for (int i = 1; i < limit; i++) {
        ancestors[vertex][i] = ancestors[ancestors[vertex][i - 1]][i - 1];
    }
    for (const auto &ver : adj[vertex]) {
        if (vertex != ver) { dfs(vertex, ver, adj, ancestors, depth, limit); }
    }
}

int query(int vertex, int kth, const vector<int> &depth, const vector<vector<int>> &ancestors,
          int &limit) {
    int ancestor = vertex;
    if (depth[vertex] < kth or kth < 0) { return -123; }
    for (int comb = 0; comb < limit; comb++) {
        if (kth & 1 << comb) { ancestor = ancestors[ancestor][comb]; }
    }
    return ancestor;
}
