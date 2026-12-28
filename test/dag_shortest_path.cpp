#include "../graph/dag_shortest_path.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::size_t n = 5;
        std::vector<std::tuple<int, int, int>> edges = {
            {1, 2, 5}, {1, 5, 1}, {1, 4, 9}, {5, 4, 2}, {4, 3, 6}, {2, 3, 2},
        };

        std::vector adj(n + 1, std::vector<std::pair<int, int>>());
        for (const auto &[a, b, w] : edges) {
            adj[a].emplace_back(b, w);
        }
        std::vector<int> test_costs(n + 1);
        std::vector<int> test_path = {1, 2, 3};
        test_costs[1] = 0;
        test_costs[2] = 5;
        test_costs[3] = 7;
        test_costs[4] = 3;
        test_costs[5] = 1;
        std::vector<int> path(n + 1, -1);
        auto res = dag_shortest_path(1, adj, path);
        for (int i = 1; i <= (int) n; i++) {
            assert(res[i] == test_costs[i]);
        }
        assert(test_path == shortest_path(1, 3, path));
    }
    return 0;
}
