#include "../misc/sattoro_shuffle.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 10000;
            std::vector<int> vec = algo_test::random_vector<int>(n);
            auto copy = vec;
            sattoro_cyclic_shuffle(vec);
            assert(vec != copy);
        }
    }

    return 0;
}
