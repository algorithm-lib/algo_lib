#include "../number_theory/binary_exponentiation.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        long long a = 3, b = 14;
        long long pow = binpow(a, b);
        long long mod_pow = mod_binpow(a, b, (long long) (1e9 + 7));
        assert(pow == 4782969);
        assert(mod_pow == 4782969);
    }
    return 0;
}
