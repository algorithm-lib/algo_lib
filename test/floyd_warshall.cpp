#include "../graph/floyd_warshall.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<std::tuple<int, int, int>> edges = {{1, 2, 5}, {2, 1, 5}, {1, 5, 1}, {5, 1, 1},
                                                        {1, 4, 9}, {4, 1, 9}, {5, 4, 2}, {4, 5, 2},
                                                        {4, 3, 7}, {3, 4, 7}, {3, 2, 2}, {2, 3, 2}};
        int n = 9;
        std::vector adj_matrix(n, std::vector<int>(n, INF));
        for (const auto &[a, b, w] : edges) {
            adj_matrix[a - 1][b - 1] = w;
            adj_matrix[a - 1][a - 1] = 0;
            adj_matrix[b - 1][b - 1] = 0;
        }
        auto paths = floyd_warshall_path(adj_matrix);
        auto sp = shortest_path(0, 3, paths);
        std::vector<int> test_sp = {0, 4, 3};
        assert(sp == test_sp);
    }

    return 0;
}
