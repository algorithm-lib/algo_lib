#include "../number_theory/trial_division.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        long long n = 252;
        auto fac = factorize(n);
        auto test_cnt_prime_fac = cnt_prime_factors(n);
        auto sep_fac = sep_factors(n);
        auto blobs = factorize_blobs(n);
        auto all = factorize_all(n);
        const std::vector<long long> test_fac = {2, 2, 3, 3, 7};
        const std::vector<long long> test_sep_fac = {2, 3, 7};
        const std::vector<long long> test_blobs = {4, 9, 7};
        const std::vector<long long> test_all = {1,  2,  3,  4,  6,  7,  9,  12,  14,
                                                 18, 21, 28, 36, 42, 63, 84, 126, 252};
        std::size_t test_cnt_fac = 3;
        assert(fac == test_fac);
        assert(test_cnt_prime_fac == test_cnt_fac);
        assert(sep_fac == test_sep_fac);
        assert(blobs == test_blobs);
        assert(all == test_all);
    }
    return 0;
}
