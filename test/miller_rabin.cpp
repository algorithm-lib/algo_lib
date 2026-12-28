#include "../number_theory/miller_rabin.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        unsigned long long a = 1;
        assert(not miller_rabin(a));
    }
    // test 2
    {
        unsigned long long a = 2;
        assert(miller_rabin(a));
    }
    // test 3
    {
        unsigned long long a = 3;
        assert(miller_rabin(a));
    }
    // test 4
    {
        unsigned long long a = 4;
        assert(not miller_rabin(a));
    }
    // test 5
    {
        unsigned long long a = 998244353;
        assert(miller_rabin(a));
    }
    // test 6
    {
        unsigned long long a = 1000000000000000000;
        assert(not miller_rabin(a));
    }
    return 0;
}
