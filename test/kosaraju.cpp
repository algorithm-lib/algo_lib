#include "../graph/kosaraju.hpp"

#include <algorithm>
#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        int n = 6;
        kosaraju<int> kosaraju(n);
        std::vector<std::pair<int, int>> edges = {
            {1, 4}, {5, 2}, {3, 0}, {5, 5}, {4, 1}, {0, 3}, {4, 2},
        };
        std::size_t test_kosaraju_size = 4;
        std::vector<std::vector<int>> test_scc = {{5}, {1, 4}, {2}, {0, 3}};
        for (const auto &[a, b] : edges) {
            kosaraju.add_edge(a, b);
        }
        kosaraju.calc_scc();
        std::vector<std::vector<int>> scc;
        for (const auto &[_, s] : kosaraju.scc()) {
            scc.push_back(s);
        }
        for (auto &&v : scc) {
            std::sort(v.begin(), v.end());
        }
        std::sort(scc.begin(), scc.end());
        for (auto &&v : test_scc) {
            std::sort(v.begin(), v.end());
        }
        std::sort(test_scc.begin(), test_scc.end());
        assert(kosaraju.scc().size() == test_kosaraju_size);
        for (std::size_t i = 0; i < test_kosaraju_size; i++) {
            assert(test_scc[i].size() == scc[i].size());
            assert(test_scc[i] == scc[i]);
        }
    }
    return 0;
}
