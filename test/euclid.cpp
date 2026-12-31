#include "../number_theory/euclid.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (std::size_t _ = 0; _ < 1000; _++) {
            constexpr std::size_t n = 1 << 15;
            auto n1 = algo_test::random_numeric_range<int>(1, n),
                 n2 = algo_test::random_numeric_range<int>(1, n);
            assert(std::gcd(n1, n2) == rec_gcd(n1, n2));
            assert(std::gcd(n1, n2) == gcd(n1, n2));
            assert(std::gcd(n1, n2) == bit_gcd(n1, n2));
            assert(std::lcm(n1, n2) == lcm(n1, n2));
        }
    }
    return 0;
}
