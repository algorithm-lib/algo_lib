#include "../graph/cacti.hpp"

#include <cassert>
#include <vector>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::size_t n = 5;
        std::vector<std::pair<int, int>> edges = {{1, 2}, {2, 3}, {3, 4}, {4, 1}};
        std::vector adj(n + 1, std::vector<int>());
        for (const auto &[a, b] : edges) {
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        assert(has_even_cycle(adj));
        assert(not is_cactus(adj));
    }
    return 0;
}
