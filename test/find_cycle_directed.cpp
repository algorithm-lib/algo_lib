#include "../graph/find_cycle_directed.hpp"

#include <algorithm>
#include <cassert>
#include <vector>

#include "test_helpers.hpp"

// TODO: more tests

int main(void) {
    // test 1
    {
        int n = 5;
        std::vector<std::pair<int, int>> edges = {{0, 3}, {0, 4}, {4, 2}, {4, 3},
                                                  {4, 0}, {2, 1}, {1, 0}};
        std::vector adj(n + 1, std::vector<int>());
        for (const auto &[u, v] : edges) {
            adj[u].push_back(v);
        }
        std::vector<std::vector<int>> test_cycles = {{0, 4, 2, 1, 0}, {0, 4, 0}};
        auto cycles = find_cycles_directed(adj);
        bool has_cycle = has_directed_cycle(adj);
        assert(has_cycle);
        assert(cycles.size() == 2);
        for (auto &&v : cycles) {
            std::sort(v.begin(), v.end());
        }
        for (auto &&v : test_cycles) {
            std::sort(v.begin(), v.end());
        }
        std::sort(cycles.begin(), cycles.end());
        std::sort(test_cycles.begin(), test_cycles.end());
        assert(test_cycles == cycles);
    }
    return 0;
}
