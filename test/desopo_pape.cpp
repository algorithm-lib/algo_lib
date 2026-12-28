#include "../graph/desopo_pape.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::size_t n = 5;
        std::vector<std::tuple<int, int, int>> edges = {
            {1, 2, 5}, {1, 5, 1}, {1, 4, 9}, {5, 4, 2}, {4, 3, 6}, {2, 3, 2},
        };
        std::vector<int> test_costs(n + 1);
        std::vector<int> test_path = {1, 2, 3};
        test_costs[1] = 0;
        test_costs[2] = 5;
        test_costs[3] = 7;
        test_costs[4] = 3;
        test_costs[5] = 1;
        desopo_pape graph(n);
        for (const auto &[p, v, w] : edges) {
            graph.add_edge(p, v, w);
        }
        int start = 1, target = 3;
        graph.run(start);
        for (std::size_t i = 1; i <= n; i++) {
            assert(graph.get_cost(i) == test_costs[i]);
        }
        assert(test_path == graph.get_path(start, target));
    }
    return 0;
}
