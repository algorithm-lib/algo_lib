/*
    Algorithm: FFT
    Author: Jan
    Source:
    Description:
    Status: Untested but seems to work
    Complexity:
    Remarks:
*/
#pragma once
#include <algorithm>
#include <complex>
#include <numeric>
#include <vector>

#include "big_int.hpp"
using namespace std;

static vector<complex<double>> fft_permute(vector<complex<double>> &signal) {
    vector<complex<double>> result(signal.size());
    vector<size_t> order(signal.size());
    iota(order.begin(), order.end(), 0);
    for (size_t i = signal.size(); i >>= 1;) {
        stable_partition(order.begin(), order.end(),
                         [&](size_t index) { return (index & i) == 0; });
    }
    transform(order.begin(), order.end(), result.begin(),
              [&](size_t index) { return signal[index]; });
    return result;
}
static vector<complex<double>> fft_coefficients(size_t n) {
    vector<complex<double>> result(n / 2);
    for (size_t i = result.size(); i--;) {
        result[i] = polar(1.0, -6.28318530717958647692528676655900576 * i / n);
    }
    return result;
}
static void fft(vector<complex<double>> &signal) {
    auto n = signal.size();
    signal = fft_permute(signal);
    auto coefficients = fft_coefficients(n);
    for (size_t i = 1; i < n; i <<= 1) {
        auto deg = n / (i * 2);
        for (size_t j = 0; j < n; j += i * 2) {
            for (size_t k = 0; k < i; k++) {
                const auto &c = coefficients[k * deg];
                auto &lhs = signal[j + k];
                auto &rhs = signal[i + j + k];
                tie(lhs, rhs) = make_pair(lhs + rhs * c, lhs - rhs * c);
            }
        }
    }
}
template <class ForwardIt1, class ForwardIt2>
static big_int fft_multiply(ForwardIt1 first1, ForwardIt1 last1, ForwardIt2 first2,
                            ForwardIt2 last2) {
    auto min_size = max(distance(first1, last1), distance(first2, last2));
    size_t size = 1;
    while (size < (size_t) min_size) {
        size <<= 1;
    }
    size <<= 1;
    vector<complex<double>> data1(size);
    vector<complex<double>> data2(size);
    copy(first1, last1, data1.begin());
    copy(first2, last2, data2.begin());
    fft(data1);
    fft(data2);
    transform(data1.begin(), data1.end(), data2.begin(), data1.begin(), multiplies<>{});
    fft(data1);
    vector<long long> digit_buffer;
    digit_buffer.resize(size);
    transform(data1.begin(), data1.end(), digit_buffer.begin(),
              [&](const auto &z) { return llround(z.real() / size); });
    reverse(next(digit_buffer.begin()), digit_buffer.end());
    long long carry = 0;
    for (auto &&digit : digit_buffer) {
        long long new_digit = digit + carry;
        digit = new_digit % big_int_base;
        carry = new_digit / big_int_base;
    }
    while (!digit_buffer.empty() && digit_buffer.back() == 0) {
        digit_buffer.pop_back();
    }
    big_int result;
    result.digits.resize(digit_buffer.size());
    transform(digit_buffer.begin(), digit_buffer.end(), result.digits.begin(),
              [](long long digit) { return (int) digit; });
    return result;
}
