#include "../graph/dijkstra.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        long long n = 5, s = 2, t = 3;
        vector adj(n + 1, vector<pair<long long, long long>>());
        std::vector<std::tuple<long long, long long, long>> edges = {
            {0, 3, 5}, {0, 4, 3}, {2, 4, 2}, {4, 3, 10}, {4, 0, 7}, {2, 1, 5}, {1, 0, 1}};
        for (const auto &[a, b, w] : edges) {
            adj[a].emplace_back(b, w);
        }
        vector<long long> path(n + 1, -1);
        auto distances = dijkstra(s, adj, path);
        auto sp = shortest_path(s, t, path);
        assert(distances[t] == 11);
        assert(sp.size() == 4);
        std::vector<std::pair<long, long>> test_sp = {{2, 1}, {1, 0}, {0, 3}};
        auto last = sp[0];
        for (size_t i = 1; i < sp.size(); i++) {
            assert(last == test_sp[i - 1].first);
            assert(sp[i] == test_sp[i - 1].second);
            last = sp[i];
        }
    }
    return 0;
}
