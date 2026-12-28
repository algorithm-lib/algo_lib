#include "../graph/hopcroft_karp.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::size_t l = 4, r = 4;
        std::vector<std::pair<int, int>> edges = {
            {1, 1}, {2, 2}, {0, 0}, {3, 1}, {1, 2}, {2, 0}, {3, 2},
        };
        std::vector<std::vector<int>> vl(l), vr(r);
        for (const auto &[a, b] : edges) {
            vl[a].push_back(b);
            vr[b].push_back(a);
        }
        auto hk = hopcroft_karp(vl, vr);
        std::size_t cnt = 0;
        std::vector<std::pair<int, int>> res, test_res = {{0, 0}, {1, 1}, {2, 2}};
        for (std::size_t i = 0; i < hk.size(); i++) {
            if (hk[i] < 0) continue;
            cnt++;
            res.emplace_back(hk[i], i);
        }
        assert(cnt == 3);
        std::sort(test_res.begin(), test_res.end());
        std::sort(res.begin(), res.end());
        assert(res == test_res);
    }

    return 0;
}
