#include "../number_theory/long_multiplication.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<int> v1 = {1, 2, 3};
        std::vector<int> v2 = {1, 1, 1};
        auto fft = multiply(v1.begin(), v1.end(), v2.begin(), v2.end());
        auto naive = naive_multiply(v1.begin(), v1.end(), v2.begin(), v2.end());
        assert(fft == 35631);
        assert(naive == 35631);
    }
    return 0;
}
