#include "../number_theory/baby_step_giant_step.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        long long a = 2, b = 13, mod = 23;
        auto res = discrete_log(b, a, mod);
        assert(res == 7);
    }
    return 0;
}
