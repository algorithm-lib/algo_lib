#include "../number_theory/phi_function.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        auto cnt = phi(9);
        assert(6 == cnt);
    }
    return 0;
}
