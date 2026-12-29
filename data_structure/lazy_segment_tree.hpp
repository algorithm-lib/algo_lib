/*
    Algorithm: Lazy Segment tree
    Author: Garzzza7
    Source: the Internet
    Description: range queries, range/point updates, lazy propagation , different operations for
    queries and updates
    Status: Tested on: https://judge.yosupo.jp/problem/range_add_range_min
    Complexity:
    Remarks: queries are of type [l, r) , can take up to O(8n) memory
*/
#include <algorithm>
#include <vector>
using namespace std;

template <typename T, typename OP1, typename OP2, T NEUTRAL1, T NEUTRAL2>
struct ram_lazy_seg_tree {
    using st = size_t;
    ram_lazy_seg_tree(const st &n) {
        st log = 1;
        while (log < n) {
            log <<= 1;
        }
        _size = log;
        _vec.assign(2 * _size, NEUTRAL1);
        _lazy.assign(2 * _size, NEUTRAL2);
    }
    ram_lazy_seg_tree(const vector<T> &vec) {
        st log = 1;
        while (log < vec.size()) {
            log <<= 1;
        }
        _size = log;
        _vec.assign(2 * _size, NEUTRAL1);
        _lazy.assign(2 * _size, NEUTRAL2);
        this->build(vec);
    }

   private:
    st _size{0};
    vector<T> _vec, _lazy;
    static constexpr OP1 _op1{};
    static constexpr OP2 _op2{};

    void _build(const vector<T> &vec, const st &x, const st &lx, const st &rx) {
        if (rx - lx == 1) {
            if (lx < vec.size()) { _vec[x] = vec[lx]; }
            return;
        }
        st mid{(rx - lx) / 2 + lx};
        _build(vec, 2 * x + 1, lx, mid);
        _build(vec, 2 * x + 2, mid, rx);
        _vec[x] = _op1(_vec[2 * x + 1], _vec[2 * x + 2]);
    }

    void _apply(const st &x, const T &v) {
        _vec[x] = _op2(_vec[x], v);
        _lazy[x] = _op2(_lazy[x], v);
    }

    void _push(const st &x, const st &lx, const st &rx) {
        if (_lazy[x] == NEUTRAL2 or rx - lx == 1) { return; }
        _apply(2 * x + 1, _lazy[x]);
        _apply(2 * x + 2, _lazy[x]);
        _lazy[x] = NEUTRAL2;
    }

    void _set(const st &i, const T &v, const st &x, const st &lx, const st &rx) {
        if (rx - lx == 1) {
            _vec[x] = v;
            _lazy[x] = NEUTRAL2;
            return;
        }
        _push(x, lx, rx);
        st mid{(rx - lx) / 2 + lx};
        if (i < mid) {
            _set(i, v, 2 * x + 1, lx, mid);
        } else {
            _set(i, v, 2 * x + 2, mid, rx);
        }
        _vec[x] = _op1(_vec[2 * x + 1], _vec[2 * x + 2]);
    }

    void _update(const st &l, const st &r, const T &v, const st &x, const st &lx, const st &rx) {
        if (lx >= r or l >= rx) { return; }
        if (lx >= l and rx <= r) {
            _apply(x, v);
            return;
        }
        _push(x, lx, rx);
        st mid{(rx - lx) / 2 + lx};
        _update(l, r, v, 2 * x + 1, lx, mid);
        _update(l, r, v, 2 * x + 2, mid, rx);
        _vec[x] = _op1(_vec[2 * x + 1], _vec[2 * x + 2]);
    }

    T _query(const st &l, const st &r, const st &x, const st &lx, const st &rx) {
        if (lx >= r or l >= rx) { return NEUTRAL1; }
        if (lx >= l and rx <= r) { return _vec[x]; }
        _push(x, lx, rx);
        st mid{(rx - lx) / 2 + lx};
        T p1{_query(l, r, 2 * x + 1, lx, mid)};
        T p2{_query(l, r, 2 * x + 2, mid, rx)};
        return _op1(p1, p2);
    }

   public:
    void build(const vector<T> &vec) {
        _build(vec, 0, 0, _size);
    }

    void set(const st &i, const T &v) {
        _set(i, v, 0, 0, _size);
    }

    void update(const st &l, const st &r, const T &v) {
        _update(l, r, v, 0, 0, _size);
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
constexpr auto op1 = [](const auto &l, const auto &r) -> auto { return min(l, r); };
constexpr auto op2 = [](const auto &l, const auto &r) -> auto { return l + r; };
using lazy_segtree = ram_lazy_seg_tree<long long, decltype(op1), decltype(op2), (1LL << 62), 0LL>;
