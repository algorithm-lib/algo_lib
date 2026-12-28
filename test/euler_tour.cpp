#include "../tree/euler_tour.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<std::pair<int, int>> edges = {{1, 2}, {2, 3}, {2, 4}, {1, 5}, {1, 6}};
        int n = 6;
        std::vector adj(n + 1, std::vector<int>());
        for (const auto &[a, b] : edges) {
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        std::vector<int> test_euler = {1, 2, 3, 3, 4, 4, 2, 5, 5, 6, 6, 1};
        auto euler = euler_tour(adj, 1);
        assert(euler == test_euler);
    }
    return 0;
}
