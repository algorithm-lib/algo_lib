/*
    Algorithm: Long Multiplication
    Author: Jan
    Source:
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#pragma once
#include "big_int.hpp"
#include "fft_multiplication.hpp"
#include "karatsuba.hpp"
using namespace std;

constexpr size_t naive_multiplication_limit = 20;
constexpr size_t karatsuba_limit = 1000;
template <class ForwardIt1, class ForwardIt2>
static big_int multiply(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2, ForwardIt2 last2) {
    auto size1 = distance(first1, last1);
    auto size2 = distance(first2, last2);
    if (size1 == 0 || size2 == 0) return {};
    if (size1 < naive_multiplication_limit || size2 < naive_multiplication_limit)
        return naive_multiply(first1, last1, first2, last2);
    if (size1 < karatsuba_limit || size2 < karatsuba_limit)
        return karatsuba(first1, last1, first2, last2);
    return fft_multiply(first1, last1, first2, last2);
}
template <class ForwardIt1, class ForwardIt2>
static big_int naive_multiply(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2,
                              ForwardIt2 last2) {
    big_int result;
    result.digits.resize(distance(first1, last1) + distance(first2, last2));
    auto out = result.digits.begin();
    for (auto it = first1; it != last1; ++it, ++out) {
        long long digit = *it;
        long long carry = 0;
        auto out2 = out;
        for (auto it2 = first2; it2 != last2; ++it2, ++out2) {
            long long new_digit = *out2 + digit * *it2 + carry;
            *out2 = new_digit % big_int_base;
            carry = new_digit / big_int_base;
        }
        *out2 = (int) carry;
    }
    while (!result.digits.empty() && result.digits.back() == 0) {
        result.digits.pop_back();
    }
    return result;
}
