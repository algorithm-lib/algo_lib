/*
    Algorithm: Segment Tree
    Author: Garzzza7
    Source: the Internet
    Description: range queries , point updates , queries are of type [l , r)
    Status:
    Complexity:
    Remarks: worst case O(4n) memory
*/
#include <iostream>
#include <vector>
using namespace std;

template <typename T, typename OP, T NEUTRAL>
struct ram_seg_tree {
    ram_seg_tree(const size_t &n) {
        size_t log = 1;
        while (log < n) {
            log <<= 1;
        }
        _size = log;
        _vec.assign(2 * _size, NEUTRAL);
    }

    ram_seg_tree(const vector<T> &vec) {
        this->build(vec);
    }

   private:
    size_t _size{0};
    vector<T> _vec;
    static constexpr OP _op{};

    void _build(const vector<T> &arr, const size_t &x, const size_t &lx, const size_t &rx) {
        if (rx - lx == 1) {
            if (lx < arr.size()) { _vec[x] = arr[lx]; }
            return;
        }
        size_t mid = (rx - lx) / 2 + lx;
        _build(arr, 2 * x + 1, lx, mid);
        _build(arr, 2 * x + 2, mid, rx);
        _vec[x] = _op(_vec[2 * x + 1], _vec[2 * x + 2]);
    }

    void _set(const size_t &i, const T &v, const size_t &x, const size_t &lx, const size_t &rx) {
        if (rx - lx == 1) {
            _vec[x] = v;
            return;
        }
        size_t mid = (rx - lx) / 2 + lx;
        if (i < mid) {
            _set(i, v, 2 * x + 1, lx, mid);
        } else {
            _set(i, v, 2 * x + 2, mid, rx);
        }
        _vec[x] = _op(_vec[2 * x + 1], _vec[2 * x + 2]);
    }

    T _query(const size_t &l, const size_t &r, const size_t &x, const size_t &lx,
             const size_t &rx) {
        if (lx >= r or l >= rx) { return NEUTRAL; }
        if (lx >= l and rx <= r) { return _vec[x]; }
        size_t mid = (rx - lx) / 2 + lx;
        T p1 = _query(l, r, 2 * x + 1, lx, mid);
        T s2 = _query(l, r, 2 * x + 2, mid, rx);
        return _op(p1, s2);
    }

   public:
    void build(const vector<T> &arr) {
        _build(arr, 0, 0, _size);
    }
    void set(const size_t &i, const T &v) {
        _set(i, v, 0, 0, _size);
    }
    T query(const size_t &l, const size_t &r) {
        return _query(l, r, 0, 0, _size);
    }
    const size_t &size(void) {
        return _size;
    }
    const vector<T> &vec(void) {
        return _vec;
    }
};
constexpr auto op = [](const auto &l, const auto &r) -> auto { return l + r; };
using segtree = ram_seg_tree<long long, decltype(op), 0>;
