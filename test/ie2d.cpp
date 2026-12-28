#include "../data_structure/ie2d.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<std::vector<long long>> vec = {
            {1, 1, 1, 1},
            {1, 1, 1, 1},
            {1, 1, 1, 1},
            {1, 1, 1, 1},
        };
        IE2D ie(vec);
        assert(ie.query(1, 1, 4, 4) == 16LL);
        assert(ie.query(1, 1, 4, 3) == 12LL);
        assert(ie.query(1, 1, 4, 2) == 8LL);
        assert(ie.query(1, 1, 4, 2) == 8LL);
        assert(ie.query(1, 1, 4, 1) == 4LL);
        assert(ie.query(1, 1, 3, 4) == 12LL);
        assert(ie.query(1, 1, 2, 4) == 8LL);
        assert(ie.query(1, 1, 1, 4) == 4LL);
    }
    return 0;
}
