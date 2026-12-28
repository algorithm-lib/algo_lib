#include "../graph/edmonds_karp.hpp"

#include <cassert>
#include <cstdint>
#include <vector>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    // function version
    {
        std::vector<std::tuple<int, int, int>> edges = {
            {0, 1, 5},  {0, 2, 10}, {0, 3, 5},  {1, 4, 10},  {2, 1, 15}, {2, 5, 20},
            {3, 6, 10}, {4, 7, 10}, {4, 5, 25}, {5, 3, 5},   {5, 8, 30}, {6, 8, 5},
            {6, 9, 10}, {7, 10, 5}, {8, 4, 15}, {8, 10, 15}, {8, 9, 5},  {9, 10, 10}};
        int n = 11;
        std::vector adj(n, std::vector<int>());
        std::vector capa(n, std::vector<int>(n, INT32_MIN));
        for (const auto &[from, to, cap] : edges) {
            adj[from].push_back(to);
            adj[to].push_back(from);
            capa[from][to] = cap;
            capa[to][from] = 0;
        }
        assert(maxflow(0, n - 1, adj, capa) == 20);
    }
    // test 2
    // struct version
    {
        std::vector<std::tuple<int, int, int>> edges = {
            {0, 1, 5},  {0, 2, 10}, {0, 3, 5},  {1, 4, 10},  {2, 1, 15}, {2, 5, 20},
            {3, 6, 10}, {4, 7, 10}, {4, 5, 25}, {5, 3, 5},   {5, 8, 30}, {6, 8, 5},
            {6, 9, 10}, {7, 10, 5}, {8, 4, 15}, {8, 10, 15}, {8, 9, 5},  {9, 10, 10}};

        std::size_t n = 11;
        edmonds_karp ek(n);
        for (const auto &[from, to, cap] : edges) {
            ek.add_edge(from, to, cap);
        }
        assert(ek.maxflow(0, n - 1) == 20);
    }

    return 0;
}
