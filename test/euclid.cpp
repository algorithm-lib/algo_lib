#include "../number_theory/euclid.hpp"

#include <cassert>
#include <numeric>
#include <random>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 300; _++) {
            constexpr std::size_t n = 10000;
            std::random_device rd;
            std::mt19937_64 gen(rd());
            std::uniform_int_distribution<int> dist(1, n);
            int n1 = dist(gen), n2 = dist(gen);
            assert(std::gcd(n1, n2) == rec_gcd(n1, n2));
            assert(std::gcd(n1, n2) == gcd(n1, n2));
            assert(std::gcd(n1, n2) == bit_gcd(n1, n2));
            assert(std::lcm(n1, n2) == lcm(n1, n2));
        }
    }
    return 0;
}
