#include "../misc/fast_prefix_xor.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        long long xo = 0;
        long long n = 100000000;
        for (long long i = 1; i <= n; i++) {
            xo ^= i;
        }
        assert((fast_xor(n) == xo));
    }
    return 0;
}
