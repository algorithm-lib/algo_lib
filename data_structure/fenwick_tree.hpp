/*
    Algorithm: Fenwick Tree
    Author: Garzzza7
    Source: the Internet
    Description: enhanced prefix sum , range queries , point updates , queries are of type <l , r>
    Status: Tested on: https://judge.yosupo.jp/problem/point_add_range_sum
    Complexity: O(nlogn) build , O(logn) update , O(logn) query
    Remarks: uses O(n) memory , 0-indexed for queries and updates , lower_bound is NOT TESTED
*/
#include <vector>
using namespace std;

template <typename T, typename OP>
struct fenwick {
   private:
    size_t _size;
    vector<T> _vec;
    static constexpr OP op{};

   public:
    fenwick(const int &n)
        : _size(n + 1) {
        _vec.assign(_size, 0);
    }

    fenwick(const vector<T> &vec)
        : _size((int) vec.size() + 1) {
        _vec.assign(_size, 0);
        for (int i = 0; i < (int) vec.size(); i++) {
            add(i, vec[i]);
        }
    }

    void add(size_t idx, const T &val) {
        idx++;
        while (idx < _size) {
            _vec[idx] = op(_vec[idx], val);
            idx += idx & -idx;
        }
    }

    T query(int l, int r) {
        auto calc = [this](int idx) -> T {
            idx++;
            T res = 0;
            while (idx > 0) {
                res = op(res, _vec[idx]);
                idx -= idx & -idx;
            }
            return res;
        };
        return calc(r) - (l ? calc(l - 1) : 0);
    }

    size_t lower_bound(const T &v) {
        // TODO: test
        // https://codeforces.com/blog/entry/61364
        size_t idx = 0;
        T pow = 1;
        while ((pow << 1) <= _size) {
            pow <<= 1;
        }
        while (pow) {
            if (idx + pow <= _size and _vec[idx + pow] < v) {
                v -= _vec[idx + pow];
                idx += pow;
            }
            pow >>= 1;
        }
        return idx;
    }
};

constexpr auto op = [](const auto &a, const auto &b) -> auto { return a + b; };
using fen = fenwick<long long, decltype(op)>;
