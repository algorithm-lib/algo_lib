/*
    A bunch of functions which are supposed to make testing less of a pain in the rear.
*/
#pragma once

/*
    TODO:
    random_matrix
    random_graph
    random_tree
*/

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <exception>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace algo_test {
inline std::mt19937_64 &random_engine(void) {
    static std::mt19937_64 gen{std::random_device{}()};
    return gen;
}

inline void set_seed(const unsigned long long seed) {
    random_engine().seed(seed);
}

inline void randomize_seed(void) {
    random_engine().seed(std::random_device{}());
}

std::string random_string_lowercase(const std::size_t &len) {
    const std::string chars = "abcdefghijklmnopqrstuvwxyz";
    auto &&gen = random_engine();
    static std::uniform_int_distribution<> dist(0, static_cast<int>(chars.size()) - 1);
    std::string res(len, '\0');
    for (auto &&c : res) {
        c = chars[dist(gen)];
    }
    return res;
}

std::string random_string_uppercase(const std::size_t &len) {
    const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    auto &&gen = random_engine();
    static std::uniform_int_distribution<> dist(0, static_cast<int>(chars.size()) - 1);
    std::string res(len, '\0');
    for (auto &&c : res) {
        c = chars[dist(gen)];
    }
    return res;
}

std::string random_string_lowercase_with_digits(const std::size_t &len) {
    const std::string chars = "abcdefghijklmnopqrstuvwxyz0123456789";
    auto &&gen = random_engine();
    static std::uniform_int_distribution<> dist(0, static_cast<int>(chars.size()) - 1);
    std::string res(len, '\0');
    for (auto &&c : res) {
        c = chars[dist(gen)];
    }
    return res;
}

std::string random_string_uppercase_with_digits(const std::size_t &len) {
    const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    auto &&gen = random_engine();
    static std::uniform_int_distribution<> dist(0, static_cast<int>(chars.size()) - 1);
    std::string res(len, '\0');
    for (auto &&c : res) {
        c = chars[dist(gen)];
    }
    return res;
}

std::string random_string_ascii(const std::size_t &len) {
    const std::string chars =
        " !\"#$%&'()*+,-./"
        "0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
    auto &&gen = random_engine();
    static std::uniform_int_distribution<> dist(0, static_cast<int>(chars.size()) - 1);
    std::string res(len, '\0');
    for (auto &&c : res) {
        c = chars[dist(gen)];
    }
    return res;
}

template <typename T>
T random_numeric(void) {
    static_assert(std::is_arithmetic_v<T>, "Given type is not numeric !!!");
    auto &&gen = random_engine();
    if constexpr (std::is_integral_v<T>) {
        static std::uniform_int_distribution<T> dist(std::numeric_limits<T>::lowest(),
                                                     std::numeric_limits<T>::max());
        return dist(gen);
    } else {
        static std::uniform_real_distribution<T> dist(std::numeric_limits<T>::lowest(),
                                                      std::numeric_limits<T>::max());
        return dist(gen);
    }
}

template <typename T>
T random_numeric_positive(void) {
    static_assert(std::is_arithmetic_v<T>, "Given type is not numeric !!!");
    auto &&gen = random_engine();
    if constexpr (std::is_integral_v<T>) {
        static std::uniform_int_distribution<T> dist(static_cast<T>(0),
                                                     std::numeric_limits<T>::max());
        return dist(gen);
    } else {
        static std::uniform_real_distribution<T> dist(static_cast<T>(0),
                                                      std::numeric_limits<T>::max());
        return dist(gen);
    }
}

template <typename T>
T random_numeric_range(const T &min, const T &max) {
    static_assert(std::is_arithmetic_v<T>, "Given type is not numeric!!!");
    auto &&gen = random_engine();
    if constexpr (std::is_integral_v<T>) {
        static std::uniform_int_distribution<T> dist(min, max);
        return dist(gen);
    } else {
        static std::uniform_real_distribution<T> dist(min, max);
        return dist(gen);
    }
}

template <typename T>
std::vector<T> random_vector(const std::size_t &len) {
    static_assert(std::is_arithmetic_v<T> or std::is_same_v<T, std::string>, "Unsupported type!!!");
    std::vector<T> res;
    res.reserve(len);
    for (std::size_t _ = 0; _ < len; _++) {
        if constexpr (std::is_arithmetic_v<T>) {
            res.emplace_back(algo_test::random_numeric<T>());
        } else if constexpr (std::is_same_v<T, std::string>) {
            res.emplace_back(algo_test::random_string_lowercase(
                algo_test::random_numeric_range<std::size_t>(0, 100)));
        }
    }
    return res;
}

template <typename T>
std::vector<T> random_vector_range(const std::size_t &len, const T &l, const T &r) {
    static_assert(std::is_arithmetic_v<T> or std::is_same_v<T, std::string>, "Unsupported type!!!");
    std::vector<T> res;
    res.reserve(len);
    for (std::size_t _ = 0; _ < len; _++) {
        if constexpr (std::is_arithmetic_v<T>) {
            res.emplace_back(algo_test::random_numeric_range<T>(l, r));
        } else if constexpr (std::is_same_v<T, std::string>) {
            // TODO: what to do here?
            res.emplace_back(algo_test::random_string_lowercase(
                algo_test::random_numeric_range<std::size_t>(0, 100)));
        }
    }
    return res;
}

} // namespace algo_test
