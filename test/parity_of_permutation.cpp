#include "../misc/parity_of_permutation.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<int> perm = {1, 3, 4, 0, 2};
        assert(not parity(perm));
    }
    // test 2
    {
        std::vector<int> perm = {0, 1, 2, 3, 4};
        assert(parity(perm));
    }
    return 0;
}
