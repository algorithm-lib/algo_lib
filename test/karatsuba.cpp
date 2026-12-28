#include "../number_theory/karatsuba.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<unsigned long long> v1 = {1};
        std::vector<unsigned long long> v2 = {2, 5};
        auto res = karatsuba(v1.begin(), v1.end(), v2.begin(), v2.end());
        assert(res == big_int(52));
    }
    return 0;
}
