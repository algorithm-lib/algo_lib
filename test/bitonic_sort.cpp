#include "../sorting/bitonic_sort.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 100000;
            std::vector<int> vec = algo_test::random_vector<int>(n);
            auto copy = vec;
            std::sort(vec.begin(), vec.end());
            bitonic_sort(copy);
            assert(vec == copy);
        }
    }
    return 0;
}
