#include "../graph/union_find_by_rank.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        constexpr int n = 4;
        dsu_rank<long long> dsu(n);
        assert(not dsu.is_same_set(0, 1));
        dsu.unite(0, 1);
        dsu.unite(2, 3);
        assert(dsu.is_same_set(0, 1));
        assert(not dsu.is_same_set(1, 2));
        dsu.unite(0, 2);
        assert(dsu.is_same_set(1, 3));
    }
    return 0;
}
