/*
    Algorithm: Matrix class
    Author: Garzzza7
    Source: common knowledge
    Description:
    Status: I used it a few times mostly for matrix exponentiation and personal calculations
    Complexity:
    Remarks: This is not the most optimzed version , for a better (and more compilated version) got
    to optimzed_matrix.hpp
*/
#include <cassert>
#include <cstdio>
#include <vector>
using namespace std;

template <typename T = int>
struct matrix {
    bool is_transposed{false};
    size_t n, m;
    vector<vector<T>> mat;

    matrix(const matrix &) = default;
    matrix(matrix &&) = default;
    matrix &operator=(matrix &&) = default;
    ~matrix(void) = default;

    matrix(const vector<vector<T>> &in)
        : n(in.size()),
          m(in[0].size()),
          mat(in) {
    }

    matrix(size_t n, size_t m)
        : n(n),
          m(m),
          mat(vector(n, vector<T>(m, 0))) {
    }

    friend matrix operator+(const matrix &lhs, const matrix &rhs) {
        assert(lhs.mat.size() == rhs.mat.size());
        assert(lhs.mat[0].size() == rhs.mat[0].size());
        const auto &n = rhs.mat.size();
        const auto &m = rhs.mat[0].size();
        matrix ret(n, m);
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                ret.mat[i][j] += lhs.mat[i][j] + rhs.mat[i][j];
            }
        }
        return ret;
    }

    matrix &operator+=(const matrix &rhs) {
        assert(this->mat.size() == rhs.mat.size());
        assert(this->mat[0].size() == rhs.mat[0].size());
        const auto &n = rhs.mat.size();
        const auto &m = rhs.mat[0].size();
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                this->mat[i][j] += rhs.mat[i][j];
            }
        }
        return *this;
    }

    friend matrix operator*(const matrix &lhs, const matrix &rhs) {
        assert(lhs.mat[0].size() == rhs.mat.size());
        const auto &n = lhs.mat.size();
        const auto &p = rhs.mat[0].size();
        const auto &m = lhs.mat[0].size();
        matrix ret(n, p);
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < p; j++) {
                for (size_t k = 0; k < m; k++) {
                    ret.mat[i][j] += lhs.mat[i][k] * rhs.mat[k][j];
                }
            }
        }
        return ret;
    }

    matrix &operator*=(const matrix &rhs) {
        assert(this->mat[0].size() == rhs.mat.size());
        const auto &n = this->mat[0].size();
        const auto &m = this->mat.size();
        const auto &p = rhs.mat[0].size();
        matrix tmp(m, p);
        for (size_t i = 0; i < m; i++) {
            for (size_t j = 0; j < p; j++) {
                for (size_t k = 0; k < n; k++) {
                    tmp.mat[i][j] += this->mat[i][k] * rhs.mat[k][j];
                }
            }
        }
        *this = move(tmp);
        return *this;
    }

    matrix &operator*=(const T &scalar) {
        const auto &n = this->mat.size();
        const auto &m = this->mat[0].size();
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                this->mat[i][j] *= scalar;
            }
        }
        return *this;
    }

    matrix &operator=(const matrix &rhs) {
        assert(this->mat.size() == rhs.mat.size());
        assert(this->mat[0].size() == rhs.mat[0].size());
        if (this == &rhs) { return *this; }
        const auto &n = rhs.mat.size();
        const auto &m = rhs.mat[0].size();
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                this->mat[i][j] = rhs.mat[i][j];
            }
        }
        return *this;
    }

    bool operator==(const matrix &rhs) const {
        return this->mat == rhs.mat;
    }

    void transpose(void) {
        const auto &n = this->mat.size();
        const auto &m = this->mat[0].size();
        matrix tmp(m, n);
        for (size_t j = 0; j < m; j++) {
            for (size_t i = 0; i < n; i++) {
                tmp.mat[j][i] = this->mat[i][j];
            }
        }
        *this = move(tmp);
        swap(this->m, this->n);
        this->is_transposed ^= 1;
    }

    bool is_square(void) {
        return this->m == this->n;
    }

    void expo(unsigned int b) {
        assert(this->is_square());
        const auto &n = this->mat.size();
        matrix<T> tmp(n, n);
        for (size_t i = 0; i < n; i++) {
            tmp.mat[i][i] = 1;
        }
        while (b) {
            if (b & 1) { tmp = tmp * *this; }
            *this = *this * *this;
            b >>= 1;
        }
        *this = move(tmp);
    }
};
