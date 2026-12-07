/*
    Algorithm: Big Int class
    Author: Jan
    Source:
    Description:
    Status: Untested but seems to work fine
    Complexity:
    Remarks:
*/
#pragma once

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

class big_int;

template <class ForwardIt1, class ForwardIt2>
static big_int multiply(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2, ForwardIt2 last2);

template <class ForwardIt1, class ForwardIt2>
static big_int naive_multiply(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2,
                              ForwardIt2 last2);

template <class ForwardIt1, class ForwardIt2>
static big_int karatsuba(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2, ForwardIt2 last2);

template <class ForwardIt1, class ForwardIt2>
static big_int fft_multiply(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2,
                            ForwardIt2 last2);

template <class ForwardIt1, class ForwardIt2>
static big_int add(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2, ForwardIt2 last2);

constexpr int big_int_base = 10;
constexpr int log10_big_int_base = 1;
class big_int {
   public:
    big_int() = default;
    big_int(long long value) {
        *this = value;
    }
    bool operator!() const {
        return digits.empty();
    }
    friend bool operator==(const big_int &lhs, const big_int &rhs) {
        return lhs.negative == rhs.negative && lhs.digits == rhs.digits;
    }
    friend bool operator!=(const big_int &lhs, const big_int &rhs) {
        return !(lhs == rhs);
    }
    friend bool operator<(const big_int &lhs, const big_int &rhs) {
        if (lhs.negative && !rhs.negative) return true;
        if (!lhs.negative && rhs.negative) return false;
        if (lhs.digits.size() < rhs.digits.size()) return true;
        if (lhs.digits.size() > rhs.digits.size()) return false;
        return lexicographical_compare(lhs.digits.rbegin(), lhs.digits.rend(), rhs.digits.rbegin(),
                                       rhs.digits.rend());
    }
    friend bool operator>(const big_int &lhs, const big_int &rhs) {
        return rhs < lhs;
    }
    friend bool operator<=(const big_int &lhs, const big_int &rhs) {
        return !(rhs < lhs);
    }
    friend bool operator>=(const big_int &lhs, const big_int &rhs) {
        return !(lhs < rhs);
    }
    big_int &operator=(long long other) {
        negative = other < 0;
        if (negative) other = -other;
        digits.clear();
        while (other) {
            digits.push_back(other % big_int_base);
            other /= big_int_base;
        }
        return *this;
    }
    big_int &operator*=(long long other) {
        if (other < 0) {
            negative = !negative;
            other = -other;
        }
        long long carry = 0;
        for (auto &&digit : digits) {
            long long new_digit = digit * other + carry;
            digit = new_digit % big_int_base;
            carry = new_digit / big_int_base;
        }
        while (carry > 0) {
            digits.push_back(carry % big_int_base);
            carry /= big_int_base;
        }
        return *this;
    }
    big_int &operator+=(const big_int &other) {
        // Warning: does not support sign differences
        if (&other == this) return *this *= 2;
        if (other.digits.size() > digits.size()) {
            digits.reserve(other.digits.size() + 1);
            digits.resize(other.digits.size());
        }
        add(other.digits.begin(), other.digits.end());
        return *this;
    }
    big_int &operator-=(const big_int &other) {
        // Warning: does not support sign differences
        if (&other == this) return *this = 0;
        bool carry = false;
        auto this_it = digits.begin();
        for (auto it = other.digits.begin(); it != other.digits.end(); ++it, ++this_it) {
            auto &digit = *this_it;
            digit -= *it + carry;
            carry = digit < 0;
            if (carry) digit += big_int_base;
        }
        for (; carry && this_it != digits.end(); ++this_it) {
            auto &digit = *this_it;
            digit--;
            carry = digit < 0;
            if (carry) digit += big_int_base;
        }
        while (!digits.empty() && digits.back() == 0) {
            digits.pop_back();
        }
        return *this;
    }
    big_int &operator*=(const big_int &other) {
        return *this =
                   multiply(digits.begin(), digits.end(), other.digits.begin(), other.digits.end());
    }
    friend big_int operator*(big_int &&lhs, long long rhs) {
        big_int result = move(lhs);
        return result *= rhs;
    }
    friend big_int operator*(long long lhs, big_int &&rhs) {
        big_int result = move(rhs);
        return result *= lhs;
    }
    friend big_int operator+(const big_int &lhs, const big_int &rhs) {
        if (lhs.digits.size() < rhs.digits.size()) {
            big_int result = rhs;
            return result += lhs;
        }
        big_int result = lhs;
        return result += rhs;
    }
    friend big_int operator+(const big_int &lhs, big_int &&rhs) {
        big_int result = move(rhs);
        return result += lhs;
    }
    friend big_int operator+(big_int &&lhs, const big_int &rhs) {
        big_int result = move(lhs);
        return result += rhs;
    }
    friend big_int operator+(big_int &&lhs, big_int &&rhs) {
        if (lhs.digits.capacity() < rhs.digits.capacity()) {
            big_int result = move(rhs);
            return result += lhs;
        }
        big_int result = move(lhs);
        return result += rhs;
    }
    friend big_int operator-(const big_int &lhs, const big_int &rhs) {
        big_int result = lhs;
        return result -= rhs;
    }
    friend big_int operator-(big_int &&lhs, const big_int &rhs) {
        big_int result = move(lhs);
        return result -= rhs;
    }
    friend big_int operator*(const big_int &lhs, const big_int &rhs) {
        return multiply(lhs.digits.begin(), lhs.digits.end(), rhs.digits.begin(), rhs.digits.end());
    }
    friend istream &operator>>(istream &is, big_int &value) {
        string s;
        is >> s;
        int size = (s.size() + log10_big_int_base - 1) / log10_big_int_base;
        value.digits.resize(size);
        auto it = value.digits.rbegin();
        int counter = (s.size() - 1) % log10_big_int_base + 1;
        for (const auto &c : s) {
            if (counter == 0) {
                counter = log10_big_int_base;
                ++it;
            }
            counter--;
            *it = *it * 10 + c - '0';
        }
        return is;
    }
    friend ostream &operator<<(ostream &os, const big_int &value) {
        if (value.digits.empty()) {
            os << '0';
            return os;
        }
        os << value.digits.back();
        for_each(next(value.digits.rbegin()), value.digits.rend(),
                 [&](int digit) { os << setw(log10_big_int_base) << setfill('0') << digit; });
        return os;
    }
    double approx_log10() const {
        return (digits.size() - 1) * log10_big_int_base + log10(digits.back());
    }

   public:
    template <class ForwardIt>
    void add(ForwardIt first, ForwardIt last) {
        bool carry = false;
        auto this_it = digits.begin();
        for (auto it = first; it != last; ++it, ++this_it) {
            auto &digit = *this_it;
            digit += *it + carry;
            carry = digit >= big_int_base;
            if (carry) digit -= big_int_base;
        }
        for (; carry && this_it != digits.end(); ++this_it) {
            auto &digit = *this_it;
            digit++;
            carry = digit >= big_int_base;
            if (carry) digit -= big_int_base;
        }
        if (carry) {
            digits.push_back(1);
        } else {
            while (!digits.empty() && digits.back() == 0) {
                digits.pop_back();
            }
        }
    }

    vector<int> digits;
    bool negative = false;
};
