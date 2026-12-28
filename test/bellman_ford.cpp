#include "../graph/bellman_ford.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        int n = 5, source = 1, target = n;
        std::vector<std::tuple<int, int, int>> edges = {{1, 2, 5}, {1, 3, 3}, {1, 4, 7}, {2, 4, 3},
                                                        {3, 4, 1}, {2, 5, 2}, {4, 5, 2}};
        std::vector<int> dist(n + 1);
        std::vector<int> path(n + 1, -1);
        bool res = bellman_ford(source, edges, dist, path);
        std::vector<int> test_path = {1, 3, 4, 5};
        assert(not res);
        assert(test_path == shortest_path(source, target, path));
    }
    // test 2
    {
        int n = 4, source = 1, target = n;
        std::vector<std::tuple<int, int, int>> edges = {
            {1, 2, 3}, {1, 3, 5}, {2, 4, 1}, {2, 3, 2}, {3, 4, -7},
        };
        std::vector<int> dist(n + 1);
        std::vector<int> path(n + 1, -1);
        bool res = bellman_ford(source, edges, dist, path);
        std::vector<int> test_path = {1, 3, 4};
        assert(not res);
        assert(test_path == shortest_path(source, target, path));
    }
    // test 3
    {
        int n = 5, source = 1, target = n;
        std::vector<std::tuple<int, int, int>> edges = {
            {1, 2, 3}, {2, 3, 6}, {3, 4, 1}, {4, 5, 2}, {5, 1, -17},
        };
        std::vector<int> dist(n + 1);
        std::vector<int> path(n + 1, -1);
        bool res = bellman_ford(source, edges, dist, path);
        assert(res);
    }
    return 0;
}
