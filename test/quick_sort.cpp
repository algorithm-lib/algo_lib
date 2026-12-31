#include "../sorting/quick_sort.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 10000;
            std::vector<int> vec = algo_test::random_vector<int>(n);
            auto copy = vec;
            std::sort(vec.begin(), vec.end());
            quick_sort(copy, 0, copy.size() - 1);
            assert(vec == copy);
        }
    }
    return 0;
}
