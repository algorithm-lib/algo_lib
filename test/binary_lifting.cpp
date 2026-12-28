#include "../graph/binary_lifting.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        int n = 21345, m = 11;
        int limit = 0;
        std::vector<std::vector<int>> adj(n + 1, vector<int>());
        std::vector<std::pair<int, int>> input = {
            {321, 234},  {321, 21345}, {234, 2351}, {234, 4573}, {21345, 745}, {21345, 345},
            {2351, 312}, {2351, 312},  {312, 897},  {897, 1000}, {897, 2137},
        };
        std::vector<std::pair<int, int>> queries{
            {2137, 1}, {2137, 2}, {2137, 3}, {2137, 4}, {2137, 5}, {1000, 1}, {1000, 2}, {1000, 3},
            {1000, 4}, {1000, 5}, {4573, 1}, {4573, 2}, {312, 4},  {745, 1},  {745, 2},  {745, 3},
        };
        std::vector<int> test_acestors = {
            897, 312, 2351, 234, 321, 897, 312, 2351, 234, 321, 234, 321, -123, 21345, 321, -123,

        };
        while ((1 << limit) <= n) {
            limit++;
        }
        int root = -1;
        for (const auto &[p, v] : input) {
            adj[p].push_back(v);
            if (root == -1) root = p;
        }
        std::vector ancestors(n + 1, vector<int>(limit));
        std::vector<int> depth(n + 1, 0);
        dfs(root, root, adj, ancestors, depth, limit);
        size_t i = 0;
        for (const auto &[v, k] : queries) {
            assert(query(v, k, depth, ancestors, limit) == test_acestors[i++]);
        }
    }
    return 0;
}
