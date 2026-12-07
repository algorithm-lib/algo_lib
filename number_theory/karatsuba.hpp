/*
    Algorithm: Karatsuba
    Author: Jan
    Source:
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#pragma once
#include "big_int.hpp"
#include "long_multiplication.hpp"
using namespace std;

template <class ForwardIt1, class ForwardIt2>
static big_int add(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2, ForwardIt2 last2) {
    big_int result;
    auto size1 = distance(first1, last1);
    auto size2 = distance(first2, last2);
    if (size1 < size2) {
        result.digits.reserve(size2 + 1);
        result.digits.assign(first2, last2);
        result.add(first1, last1);
    } else {
        result.digits.reserve(size1 + 1);
        result.digits.assign(first1, last1);
        result.add(first2, last2);
    }
    return result;
}
template <class ForwardIt1, class ForwardIt2>
static big_int karatsuba(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2, ForwardIt2 last2) {
    auto size1 = distance(first1, last1);
    auto size2 = distance(first2, last2);
    auto half = max(size1, size2) / 2;
    auto middle1 = first1;
    auto middle2 = first2;
    advance(middle1, min(size1, half));
    advance(middle2, min(size2, half));
    auto z0 = multiply(first1, middle1, first2, middle2);
    auto z2 = multiply(middle1, last1, middle2, last2);
    auto z1 = add(first1, middle1, middle1, last1) * add(first2, middle2, middle2, last2) - z0 - z2;
    z1.digits.insert(z1.digits.begin(), half, 0);
    z2.digits.insert(z2.digits.begin(), half * 2, 0);
    return move(z0) + move(z1) + move(z2);
}
