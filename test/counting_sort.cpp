#include "../sorting/counting_sort.hpp"

#include <cassert>
#include <random>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 10000;
            std::vector<int> vec(n);
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<int> dist(1, n);
            for (auto &&v : vec) {
                v = dist(gen);
            }
            auto copy = vec;
            std::sort(vec.begin(), vec.end());
            auto res = cnt_sort(copy);
            assert(res == vec);
        }
    }
    return 0;
}
