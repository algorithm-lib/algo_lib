/*
    Algorithm: Floyd-Warshall All Source Shortest Path
    Author: Garzzza7
    Source: Cormen
    Description: returns matrix where [i][j] is the shortest distance between i and j
    Status:
    Complexity: (n^3)
    Remarks: note that basic floyd_warshall transforms the matrix , it does not return anything
*/
#include <cstddef>
#include <vector>
using namespace std;

constexpr int INF = 1 << 10;

template <typename T = int>
vector<vector<T>> floyd_warshall_path(vector<vector<T>> &mat) {
    size_t n = mat.size();
    vector<vector<T>> paths(n, vector<T>(n, -1));
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++) {
            if (mat[i][j] < INF) { paths[i][j] = j; }
        }
    }
    for (size_t k = 0; k < n; k++) {
        for (size_t i = 0; i < n; i++) {
            if (mat[i][k] == INF) continue;
            for (size_t j = 0; j < n; j++) {
                if (mat[k][j] == INF) continue;
                if (mat[i][k] + mat[k][j] < mat[i][j]) {
                    mat[i][j] = mat[i][k] + mat[k][j];
                    paths[i][j] = paths[i][k];
                }
            }
        }
    }
    for (size_t k = 0; k < n; k++) {
        if (mat[k][k] >= 0) continue;
        for (size_t i = 0; i < n; i++) {
            if (mat[i][k] == INF) continue;
            for (size_t j = 0; j < n; j++) {
                if (mat[k][j] == INF) continue;
                mat[i][j] = -INF;
                paths[i][j] = -1;
            }
        }
    }

    return paths;
}

template <typename T = int>
void floyd_warshall(vector<vector<T>> &mat) {
    size_t n = mat.size();
    for (size_t k = 0; k < n; k++) {
        for (size_t i = 0; i < n; i++) {
            if (mat[i][k] == INF) continue;
            for (size_t j = 0; j < n; j++) {
                if (mat[k][j] == INF) continue;
                if (mat[i][k] + mat[k][j] < mat[i][j]) { mat[i][j] = mat[i][k] + mat[k][j]; }
            }
        }
    }
}

template <typename T = int>
vector<T> shortest_path(T s, T t, const vector<vector<T>> &paths) {
    if (paths[s][t] == -1) return {};
    vector<T> sp;
    for (int curr = s; curr != t; curr = paths[curr][t]) {
        if (curr == -1) return {};
        sp.push_back(curr);
    }
    sp.push_back(t);
    return sp;
}
