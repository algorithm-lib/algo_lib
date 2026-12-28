#include "../sorting/merge_sort.hpp"

#include <algorithm>
#include <cassert>
#include <random>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 100000;
            std::vector<int> vec(n);
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<int> dist(1, n);
            for (auto &&v : vec) {
                v = dist(gen);
            }
            auto copy = vec;
            std::sort(vec.begin(), vec.end());
            merge_sort(copy, 0, (int) copy.size() - 1);
            assert(vec == copy);
        }
    }
    return 0;
}
