/*
    Algorithm: Floodfill
    Author: Garzzza7
    Source: anyone can come up with it
    Description:
    Status: Used here https://codeforces.com/contest/1829/problem/E
    Complexity:
    Remarks:
*/
#include <stack>
#include <vector>
using namespace std;

template <typename T = int>
long long iter_floodfill(vector<vector<T>> &vec, int x, int y) {
    vector vis(vec.size() + 1, vector<char>(vec[0].size() + 1, false));
    auto check = [&](int x, int y) -> bool {
        return !((x < 0 or x >= (int) vec.size() or y < 0 or y >= (int) vec[0].size()) or
                 vec[x][y] == 0 or vis[x][y]);
    };
    long long res = 0LL;
    if (check(x, y)) {
        stack<pair<int, int>> stack;
        stack.emplace(x, y);
        while (not stack.empty()) {
            const auto xx = stack.top().first;
            const auto yy = stack.top().second;
            stack.pop();
            if (check(xx, yy)) {
                vis[xx][yy] = true;
                res += vec[xx][yy];
                stack.emplace(xx, yy + 1);
                stack.emplace(xx, yy - 1);
                stack.emplace(xx - 1, yy);
                stack.emplace(xx + 1, yy);
            }
        }
    }
    return res;
}

template <typename T = int>
void rec_floodfill(vector<vector<T>> &vec, vector<vector<char>> &vis, int i, int j,
                   long long &sum) {
    if ((i < 0 or i >= (int) vec.size() or j < 0 or j >= (int) vec[0].size()) or vec[i][j] == 0 or
        vis[i][j]) {
        return;
    }
    vis[i][j] = true;
    sum += vec[i][j];
    rec_floodfill(vec, vis, i, j + 1);
    rec_floodfill(vec, vis, i, j - 1);
    rec_floodfill(vec, vis, i - 1, j);
    rec_floodfill(vec, vis, i + 1, j);
}
