#include "../tree/diameter.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        int n = 5;
        std::vector adj(n + 1, std::vector<int>());
        std::vector<std::pair<int, int>> edges{{4, 2}, {1, 4}, {5, 4}, {3, 4}};
        for (const auto &[a, b] : edges) {
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        int test_max_diameter = 3;
        std::vector<int> test_diameter = {1, 4, 2};
        assert(test_max_diameter == max_diameter(adj));
        assert(test_diameter == diameter(adj));
    }
    return 0;
}
