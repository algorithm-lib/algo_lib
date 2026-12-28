#include "../graph/boruvka.hpp"

#include <algorithm>
#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::size_t n = 4;
        std::vector<std::tuple<int, int, int>> edges = {
            {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}};
        boruvka<int> graph(n);
        for (const auto &[u, v, w] : edges) {
            graph.add_edge(u, v, w);
        }
        auto res = graph.calc_mst();
        std::vector<std::tuple<int, int, int>> tuple_res;
        tuple_res.reserve(res.size());
        for (const auto &[u, v, w] : res) {
            tuple_res.emplace_back(u, v, w);
        }
        std::vector<std::tuple<int, int, int>> test_res = {{0, 3, 5}, {0, 1, 10}, {2, 3, 4}};
        std::sort(tuple_res.begin(), tuple_res.end());
        std::sort(test_res.begin(), test_res.end());
        assert(tuple_res == test_res);
    }
    return 0;
}
