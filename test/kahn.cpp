#include "../graph/kahn.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::size_t n = 5;
        std::vector adj(n + 1, std::vector<int>());
        const std::vector<std::pair<int, int>> edges = {{0, 1}, {0, 2}, {2, 3}, {3, 4}, {0, 5}};
        std::vector<int> test_topo_order = {0, 1, 2, 5, 3, 4};
        for (const auto &[f, s] : edges) {
            adj[f].push_back(s);
        }
        auto topo_order = kahn(adj);
        assert(topo_order == test_topo_order);
    }
    return 0;
}
