#include "../misc/derangement.hpp"

#include <array>
#include <cassert>
#include <vector>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        constexpr unsigned long long num[] = {0,  1,  2,  3,  4,  5,  6,  7,  8, 9,
                                              10, 11, 12, 13, 14, 15, 16, 17, 18};
        for (const auto &n : num) {
            assert(derangement(n) == derangements[n]);
        }
    }
    return 0;
}
