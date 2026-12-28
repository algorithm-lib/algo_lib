#include "../data_structure/lazy_segment_tree.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<long long> vec = {1, 2, 3, 4, 5};
        lazy_segtree lst(vec);
        assert(lst.query(0, 5) == 1);
        lst.update(0, 3, 3LL);
        assert(lst.query(1, 4) == 4);
        lst.update(1, 4, -5LL);
        assert(lst.query(0, 3) == 0);
        lst.update(4, 5, -100LL);
        assert(lst.query(0, 5) == -95);
    }
    return 0;
}
