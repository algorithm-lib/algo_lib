#include "../graph/topological_sort.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::size_t n = 5;
        std::vector adj(n + 1, std::vector<int>());
        const std::vector<std::pair<int, int>> edges = {{0, 1}, {0, 2}, {2, 3}, {3, 4}, {0, 5}};
        std::vector<int> test_topo_order = {0, 5, 2, 3, 4, 1};
        for (const auto &[f, s] : edges) {
            adj[f].push_back(s);
        }
        auto topo_order = topo_sort(0, adj);
        assert(topo_order == test_topo_order);
    }
    return 0;
}