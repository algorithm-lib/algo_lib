/*
    Algorithm: Hopcroft-Karp matching on bipartite graphs
    Author: Jan
    Source:
    Description: returns a vector where the i-th index corresponds to the left side , and the value
    at the given index corresponds to the right side of the matching
    Status: Tested on: https://judge.yosupo.jp/submission/428288
    Complexity:
    Remarks:
*/
#include <iostream>
#include <vector>
using namespace std;

template <typename T = int>
vector<T> hopcroft_karp(const vector<vector<T>> &g_left, const vector<vector<T>> &g_right) {
    bool any_augments;
    size_t ls = g_left.size(), rs = g_right.size();
    vector<T> lay_left(ls), lay_right(rs), index_right(rs, -1), match_left(ls, -1),
        match_right(rs, -1), bfs_left, bfs_right, dfs_right;
    bfs_left.reserve(ls);
    bfs_right.reserve(rs);
    dfs_right.reserve(rs);
    do {
        fill(lay_right.begin(), lay_right.end(), -1);
        for (size_t i = 0; i < ls; i++) {
            if (match_left[i] == -1) {
                bfs_left.push_back(i);
                lay_left[i] = 0;
            } else {
                lay_left[i] = -1;
            }
        }
        any_augments = false;
        while (not bfs_left.empty()) {
            bfs_right.clear();
            for (const auto &vert : bfs_left) {
                for (const auto &edge : g_left[vert]) {
                    int &rl = lay_right[edge];
                    if (rl == -1 and edge != match_left[vert]) {
                        rl = lay_left[vert] + 1;
                        bfs_right.push_back(edge);
                    }
                }
            }
            bfs_left.clear();
            for (const auto &vert : bfs_right) {
                int rm = match_right[vert];
                if (rm == -1) {
                    any_augments = true;
                    bfs_left.clear();
                    break;
                } else {
                    lay_left[rm] = lay_right[vert] + 1;
                    bfs_left.push_back(rm);
                }
            }
        }
        if (any_augments) {
            for (const auto &start : bfs_right) {
                if (match_right[start] == -1) {
                    dfs_right.push_back(start);
                    while (not dfs_right.empty()) {
                        int vert = dfs_right.back();
                        const auto &gr = g_right[vert];
                        int &rc = index_right[vert];
                        rc++;
                        if (rc == static_cast<int>(gr.size())) {
                            rc = -1;
                            dfs_right.pop_back();
                        } else {
                            int child = gr[rc];
                            int &ll = lay_left[child];
                            if (ll == lay_right[vert] - 1) {
                                int lm = match_left[child];
                                if (lm == -1) {
                                    for (const auto &right : dfs_right) {
                                        int &rc = index_right[right];
                                        int left = g_right[right][rc];
                                        match_left[left] = right;
                                        match_right[right] = left;
                                        rc = -1;
                                    }
                                    dfs_right.clear();
                                } else if (lay_right[lm] == ll - 1) {
                                    dfs_right.push_back(lm);
                                }
                                ll = -1;
                            }
                        }
                    }
                }
            }
        }
    } while (any_augments);
    return match_left;
}
