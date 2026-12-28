#include "../data_structure/skew_heap.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <random>
#include <vector>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        min_skew_heap sh1, sh2, sh3;
        sh1.insert(10);
        sh1.insert(4);
        sh2.insert(7);
        sh2.insert(2);
        sh3.insert(-123);
        sh3.insert(931286);

        sh1.merge(sh2);

        min_skew_heap sh4 = merge(sh1, sh3);

        constexpr long long test_res[] = {-123, 2, 4, 7, 10, 931286};

        std::size_t i = 0;
        while (not sh4.empty()) {
            assert(sh4.top() == test_res[i++]);
            sh4.pop();
        }
    }
    // test 2
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 1000000;
            std::vector<int> vec(n);
            std::random_device rd;
            std::mt19937_64 gen(rd());
            std::uniform_int_distribution<int> dist(1, n);
            for (auto &&v : vec) {
                v = dist(gen);
            }
            min_skew_heap sh;
            for (const auto &v : vec) {
                sh.insert(v);
            }
            std::sort(vec.begin(), vec.end());
            std::size_t i = 0;
            while (not sh.empty()) {
                assert(sh.top() == vec[i++]);
                sh.pop();
            }
        }
    }
    // test 3
    {
        max_skew_heap sh1, sh2, sh3;
        sh1.insert(10);
        sh1.insert(4);
        sh2.insert(7);
        sh2.insert(2);
        sh3.insert(-123);
        sh3.insert(931286);

        sh1.merge(sh2);

        max_skew_heap sh4 = merge(sh1, sh3);

        constexpr long long test_res[] = {931286, 10, 7, 4, 2, -123};

        std::size_t i = 0;
        while (not sh4.empty()) {
            assert(sh4.top() == test_res[i++]);
            sh4.pop();
        }
    }
    // test 4
    {
        for (int _ = 0; _ < 10; _++) {
            constexpr std::size_t n = 1000000;
            std::vector<int> vec(n);
            std::random_device rd;
            std::mt19937_64 gen(rd());
            std::uniform_int_distribution<int> dist(1, n);
            for (auto &&v : vec) {
                v = dist(gen);
            }
            max_skew_heap sh;
            for (const auto &v : vec) {
                sh.insert(v);
            }
            std::sort(vec.begin(), vec.end(), std::greater<>());
            std::size_t i = 0;
            while (not sh.empty()) {
                assert(sh.top() == vec[i++]);
                sh.pop();
            }
        }
    }

    return 0;
}
