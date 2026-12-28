#include "../data_structure/disjoint_sparse_table.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<long long> vec = {2, 10, 1, 100};
        RMQ dst(vec);
        assert(dst.query(0, 1) == 2);
        assert(dst.query(0, 2) == 2);
        assert(dst.query(0, 3) == 1);
        assert(dst.query(0, 4) == 1);
        assert(dst.query(1, 2) == 10);
        assert(dst.query(1, 3) == 1);
        assert(dst.query(1, 4) == 1);
        assert(dst.query(2, 3) == 1);
        assert(dst.query(2, 4) == 1);
        assert(dst.query(3, 4) == 100);
    }
    return 0;
}
