#include "../misc/hash_function.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (auto i = 0; i < 100000; i++) {
            auto curr = algo_test::random_numeric_range<unsigned>(1, 1 << 30);
            assert(hash32(curr) != curr);
        }
    }
    // test 2
    {
        for (auto i = 0; i < 100000; i++) {
            auto curr = algo_test::random_numeric_range<unsigned>(1, 1 << 30);
            assert(unhash32(curr) != curr);
        }
    }
    // test 3
    {
        for (auto i = 0; i < 100000; i++) {
            auto curr = algo_test::random_numeric_range<unsigned long long>(1, 1ULL << 60);
            assert(hash64(curr) != curr);
        }
    }
    // test  4
    {
        for (auto i = 0; i < 100000; i++) {
            auto curr = algo_test::random_numeric_range<unsigned long long>(1, 1ULL << 60);
            assert(unhash64(curr) != curr);
        }
    }
    return 0;
}
