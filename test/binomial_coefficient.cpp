#include "../number_theory/binomial_coefficient.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        long long n = 1000, k = 2, mod = 7919;
        long long a = mult_bin_coeff(n, k);
        long long b = rec_bin_coeff(n, k);
        auto c = mod_bin_coeff(n, mod);
        long long d = mod_mult_bin_coeff(n, k, mod);
        long long test_mult_bin_coeff = 499500;
        long long test_rec_bin_coeff = 499500;
        long long test_mod_bin_coeff = 603;
        long long test_mod_mult_bin_coeff = 603;
        assert(a == test_mult_bin_coeff);
        assert(b == test_rec_bin_coeff);
        assert(c[n][k] == test_mod_bin_coeff);
        assert(d == test_mod_mult_bin_coeff);
    }

    return 0;
}
