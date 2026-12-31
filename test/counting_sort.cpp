#include "../sorting/counting_sort.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 10000;
            std::vector<int> vec = algo_test::random_vector_range<int>(n, 1, n);
            auto copy = vec;
            std::sort(vec.begin(), vec.end());
            auto res = cnt_sort(copy);
            assert(res == vec);
        }
    }
    return 0;
}
