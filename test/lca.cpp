#include "../tree/lca.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::size_t n = 5;
        std::vector<int> vec = {0, 0, 2, 2};
        std::vector adj(n + 1, std::vector<int>());
        for (std::size_t i = 1; i < n; i++) {
            adj[i].push_back(vec[i - 1]);
            adj[vec[i - 1]].push_back(i);
        }
        std::vector<std::pair<int, int>> queries = {{0, 1}, {0, 4}, {1, 2}, {2, 3}, {3, 4}};
        std::vector<int> test_res = {0, 0, 0, 2, 2};
        lca<int> lca(adj);
        std::size_t iter = 0;
        for (const auto &[l, r] : queries) {
            assert(lca.query(l, r) == test_res[iter++]);
        }
    }
    return 0;
}
