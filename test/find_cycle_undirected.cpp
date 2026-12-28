#include "../graph/find_cycle_undirected.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        int n = 4;
        std::vector<std::pair<int, int>> edges = {{1, 2}, {2, 3}, {3, 4}, {2, 4}};
        std::vector adj(n + 1, std::vector<int>());
        for (const auto &[a, b] : edges) {
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        auto cycle = find_cycles_undirected(adj);
        bool has_cycle = has_undirected_cycle(adj);
        std::vector<int> test_cycle = {2, 4, 3, 2};
        assert(has_cycle);
        assert(cycle == test_cycle);
    }
    return 0;
}
