#include "../sorting/merge_sort.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 100000;
            std::vector<int> vec = algo_test::random_vector<int>(n);
            auto copy = vec;
            std::sort(vec.begin(), vec.end());
            merge_sort(copy, 0, (int) copy.size() - 1);
            assert(vec == copy);
        }
    }
    return 0;
}
