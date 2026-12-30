#include "../string/rolling_hash.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        constexpr std::size_t n = 1000;
        for (std::size_t _ = 0; _ < n; _++) {
            constexpr std::size_t len = 100;
            std::string s = "", t = algo_test::random_string_ascii(len);
            for (std::size_t i = 0; i < 100; i++) {
                s.append(t);
            }
            auto hashed_s = rolling_hash(s);
            auto hashed_t = rolling_hash(t);
            for (std::size_t i = 0; i < s.size() - t.size(); i++) {
                auto q1 = query_hash(hashed_s, i, i + t.size());
                auto q2 = query_hash(hashed_t, 0, t.size());
                if (i % t.size() == 0) {
                    assert(q1 == q2);
                } else {
                    assert(q1 != q2);
                }
            }
        }
    }
    // test 2
    {
        constexpr std::size_t n = 1000;
        for (std::size_t _ = 0; _ < n; _++) {
            constexpr std::size_t len = 100;
            std::string s = "", t = algo_test::random_string_lowercase(len);
            for (std::size_t i = 0; i < 100; i++) {
                s.append(t);
            }
            auto hashed_s = rolling_hash(s);
            auto hashed_t = rolling_hash(t);
            for (std::size_t i = 0; i < s.size() - t.size(); i++) {
                auto q1 = query_hash(hashed_s, i, i + t.size());
                auto q2 = query_hash(hashed_t, 0, t.size());
                if (i % t.size() == 0) {
                    assert(q1 == q2);
                } else {
                    assert(q1 != q2);
                }
            }
        }
    }
    // test 3
    {
        constexpr std::size_t n = 1000;
        for (std::size_t _ = 0; _ < n; _++) {
            constexpr std::size_t len = 100;
            std::string s = "", t = algo_test::random_string_uppercase(len);
            for (std::size_t i = 0; i < 100; i++) {
                s.append(t);
            }
            auto hashed_s = rolling_hash(s);
            auto hashed_t = rolling_hash(t);
            for (std::size_t i = 0; i < s.size() - t.size(); i++) {
                auto q1 = query_hash(hashed_s, i, i + t.size());
                auto q2 = query_hash(hashed_t, 0, t.size());
                if (i % t.size() == 0) {
                    assert(q1 == q2);
                } else {
                    assert(q1 != q2);
                }
            }
        }
    }
    return 0;
}
