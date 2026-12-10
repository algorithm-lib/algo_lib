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
    using st = size_t;
    ram_seg_tree(const st &n) {
        st log = 1;
        while (log < n) {
            log <<= 1;
        }
        _size = log;
        _vec.assign(2 * _size, NEUTRAL);
    }

    ram_seg_tree(const vector<T> &vec) {
        st log = 1;
        while (log < vec.size()) {
            log <<= 1;
        }
        _size = log;
        _vec.assign(2 * _size, NEUTRAL);
        this->build(vec);
    }

   private:
    st _size{0};
    vector<T> _vec;
    static constexpr OP _op{};

    void _build(const vector<T> &vec, const st &x, const st &lx, const st &rx) {
        if (rx - lx == 1) {
            if (lx < vec.size()) { _vec[x] = vec[lx]; }
            return;
        }
        st mid = (rx - lx) / 2 + lx;
        _build(vec, 2 * x + 1, lx, mid);
        _build(vec, 2 * x + 2, mid, rx);
        _vec[x] = _op(_vec[2 * x + 1], _vec[2 * x + 2]);
    }

    void _set(const st &i, const T &v, const st &x, const st &lx, const st &rx) {
        if (rx - lx == 1) {
            _vec[x] = v;
            return;
        }
        st mid = (rx - lx) / 2 + lx;
        if (i < mid) {
            _set(i, v, 2 * x + 1, lx, mid);
        } else {
            _set(i, v, 2 * x + 2, mid, rx);
        }
        _vec[x] = _op(_vec[2 * x + 1], _vec[2 * x + 2]);
    }

    T _query(const st &l, const st &r, const st &x, const st &lx, const st &rx) {
        if (lx >= r or l >= rx) { return NEUTRAL; }
        if (lx >= l and rx <= r) { return _vec[x]; }
        st mid = (rx - lx) / 2 + lx;
        T p1 = _query(l, r, 2 * x + 1, lx, mid);
        T s2 = _query(l, r, 2 * x + 2, mid, rx);
        return _op(p1, s2);
    }

   public:
    void build(const vector<T> &vec) {
        _build(vec, 0, 0, _size);
    }
    void set(const st &i, const T &v) {
        _set(i, v, 0, 0, _size);
    }
    T query(const st &l, const st &r) {
        return _query(l, r, 0, 0, _size);
    }
    const st &size(void) {
        return _size;
    }
    const vector<T> &vec(void) {
        return _vec;
    }
};
constexpr auto op = [](const auto &l, const auto &r) -> auto { return l + r; };
using segtree = ram_seg_tree<long long, decltype(op), 0>;
