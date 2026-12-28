#include "../misc/binary_search.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 10000;
            std::vector<unsigned long long> vec(n), wrongs(n);
            std::random_device rd;
            std::mt19937_64 gen(rd());
            std::uniform_int_distribution<int> dist(1, n);
            for (auto &&v : vec) {
                v = dist(gen);
            }
            std::iota(wrongs.begin(), wrongs.end(), n + 1123);
            std::sort(vec.begin(), vec.end());
            std::sort(wrongs.begin(), wrongs.end());
            for (const auto &v : vec) {
                assert(std::binary_search(vec.begin(), vec.end(), v) == bin_search(v, vec) and
                       bin_search(v, vec));
            }
            for (const auto &v : wrongs) {
                assert(std::binary_search(vec.begin(), vec.end(), v) == bin_search(v, vec) and
                       not bin_search(v, vec));
            }
        }
    }
    return 0;
}
