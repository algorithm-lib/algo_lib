#include "../misc/hash_function.hpp"

#include <cassert>
#include <random>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::random_device rd;
        std::mt19937_64 gen(rd());
        std::uniform_int_distribution<unsigned> dist(1, 1 << 30);
        for (auto i = 0; i < 100000; i++) {
            auto curr = dist(gen);
            assert(hash32(curr) != curr);
        }
    }
    // test 2
    {
        std::random_device rd;
        std::mt19937_64 gen(rd());
        std::uniform_int_distribution<unsigned> dist(1, 1 << 30);
        for (auto i = 0; i < 100000; i++) {
            auto curr = dist(gen);
            assert(unhash32(curr) != curr);
        }
    }
    // test 3
    {
        std::random_device rd;
        std::mt19937_64 gen(rd());
        std::uniform_int_distribution<unsigned long long> dist(1, 1ULL << 60);
        for (auto i = 0; i < 100000; i++) {
            auto curr = dist(gen);
            assert(hash64(curr) != curr);
        }
    }
    // test  4
    {
        std::random_device rd;
        std::mt19937_64 gen(rd());
        std::uniform_int_distribution<unsigned long long> dist(1, 1ULL << 60);
        for (auto i = 0; i < 100000; i++) {
            auto curr = dist(gen);
            assert(unhash64(curr) != curr);
        }
    }
    return 0;
}
