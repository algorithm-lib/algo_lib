#include "../graph/kruscal.hpp"

#include <cassert>
#include <map>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        int n = 4;
        const std::vector<std::tuple<int, int, long long>> vec = {
            {0, 1, 4}, {0, 2, 2}, {0, 3, 3}, {1, 2, 6}, {1, 3, 8}, {2, 3, 1}, {1, 1, 0},
        };
        std::map<std::tuple<int, int, long long>, size_t> map;
        kruscal<long long> krus(n);
        std::size_t i = 0;
        for (const auto &[u, v, w] : vec) {
            krus.add_edge(u, v, w);
            map[{u, v, w}] = i++;
        }
        auto mst = krus.calc_mst();
        unsigned long long tot = 0ULL;
        std::vector<std::size_t> res, test_res = {1, 5, 0};
        for (const auto &[u, v, w] : mst) {
            tot += w;
            res.push_back(map[{u, v, w}]);
        }
        assert(tot == 7);
        assert(res.size() == 3);
        std::sort(res.begin(), res.end());
        std::sort(test_res.begin(), test_res.end());
        assert(res == test_res);
    }
    return 0;
}
