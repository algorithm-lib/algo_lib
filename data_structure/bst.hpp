/*
    Algorithm: Binary Search Tree
    Author: Garzzza7
    Source: Cormen + the Internet
    Description:
    Status: Untested
    Complexity:
    Remarks: Note that it is not a balanced BST, the function DSW() rebalances the tree on demand.
    It would be good to add operator overloading for efficient merging.
*/
#include <iostream>
#include <vector>
using namespace std;

template <typename T, typename OP, bool allow_duplicates = true, bool run_destructor = true>
struct binary_search_tree {
   private:
    template <typename TT = T>
    struct _node_type {
        TT val;
        _node_type<TT> *l{nullptr}, *r{nullptr}, *p{nullptr};
        _node_type(const _node_type &) = delete;
        _node_type(_node_type &&) = delete;
        _node_type &operator=(const _node_type &) = delete;
        _node_type &operator=(_node_type &&) = delete;
        _node_type(const TT &v)
            : val(v) {
        }
        ~_node_type(void) = default;
        bool operator<=(const _node_type<TT> &p) const {
            return val <= p.val;
        }
        bool operator<(const _node_type<TT> &p) const {
            return val < p.val;
        }
        bool operator>=(const _node_type<TT> &p) const {
            return val >= p.val;
        }
        bool operator>(const _node_type<TT> &p) const {
            return val > p.val;
        }
        bool operator==(const _node_type<TT> &p) const {
            return val == p.val;
        }
        friend ostream &operator<<(ostream &out, const _node_type<TT> &n) {
            return out << n.val;
        }
        friend ostream &operator<<(ostream &out, const _node_type<TT> *n) {
            return out << n->val;
        }
        friend istream &operator>>(istream &in, _node_type<TT> &n) {
            return in >> n.val;
        }
    };
    using node = _node_type<T>;
    constexpr static OP _op{};
    void _in_order(node *curr, vector<T> &vec) {
        if (curr == nullptr) return;
        _in_order(curr->l, vec);
        vec.push_back(curr->val);
        _in_order(curr->r, vec);
    }
    bool _insert(const T &n, node *curr) {
        while (curr) {
            if ((not allow_duplicates) and n == curr->val) { return false; }
            if (_op(n, curr->val)) {
                if (curr->l) {
                    curr = curr->l;
                } else {
                    node *nn = new node(n);
                    curr->l = nn;
                    nn->p = curr;
                    return true;
                }
            } else {
                if (curr->r) {
                    curr = curr->r;
                } else {
                    node *nn = new node(n);
                    curr->r = nn;
                    nn->p = curr;
                    return true;
                }
            }
        }
        return false;
    }
    void _erase(const T &n, node *curr) {
        if (curr == nullptr) { return; }
        if (n == curr->val) {
            auto is_left = [](const node *node) -> bool {
                if (node->p == nullptr) return false;
                return node->p->l == node;
            };
            if (curr->l == nullptr and curr->r == nullptr) {
                if (curr->p == nullptr) {
                    _root = nullptr;
                } else if (is_left(curr)) {
                    curr->p->l = nullptr;
                } else {
                    curr->p->r = nullptr;
                }
                delete curr;
                _sz--;
            } else if (curr->l == nullptr and curr->r) {
                if (curr->p == nullptr) {
                    _root = curr->r;
                    curr->r->p = nullptr;
                } else if (is_left(curr)) {
                    curr->p->l = curr->r;
                    curr->r->p = curr->p;
                } else {
                    curr->p->r = curr->r;
                    curr->r->p = curr->p;
                }
                delete curr;
                _sz--;
            } else if (curr->l and curr->r == nullptr) {
                if (curr->p == nullptr) {
                    _root = curr->l;
                    curr->l->p = nullptr;
                } else if (is_left(curr)) {
                    curr->p->l = curr->l;
                    curr->l->p = curr->p;
                } else {
                    curr->p->r = curr->l;
                    curr->l->p = curr->p;
                }
                delete curr;
                _sz--;
            } else {
                node *succ = _find_successor(curr);
                curr->val = succ->val;
                if (is_left(succ)) {
                    succ->p->l = succ->r;
                } else {
                    succ->p->r = succ->r;
                }
                if (succ->r) { succ->r->p = succ->p; }
                delete succ;
                _sz--;
            }
        } else if (_op(n, curr->val)) {
            return _erase(n, curr->l);
        } else {
            return _erase(n, curr->r);
        }
    }
    node *_find_predecessor(node *n) {
        if (n->l) {
            node *curr = n->l;
            while (curr->r) {
                curr = curr->r;
            }
            return curr;
        }
        node *curr = n->p;
        node *buff = n;
        while (curr and buff == curr->l) {
            buff = curr;
            curr = curr->p;
        }
        return curr;
    }
    node *_find_successor(node *n) {
        if (n->r) {
            node *curr = n->r;
            while (curr->l) {
                curr = curr->l;
            }
            return curr;
        }
        node *curr = n->p;
        node *buff = n;
        while (curr and buff == curr->r) {
            buff = curr;
            curr = curr->p;
        }
        return curr;
    }
    node *_root{nullptr};
    size_t _sz;
    size_t _height;

   public:
    binary_search_tree(void)
        : _sz(0),
          _height(0) {
    }
    binary_search_tree(binary_search_tree &&) = delete;
    binary_search_tree &operator=(binary_search_tree &&) = delete;
    binary_search_tree(const binary_search_tree &) = delete;
    binary_search_tree &operator=(const binary_search_tree &) = delete;
    binary_search_tree(const T &v)
        : _root(new node(v)),
          _sz(1),
          _height(0) {
    }
    ~binary_search_tree(void) {
        if constexpr (run_destructor) {
            if (_root == nullptr) return;
            auto walk = [](const auto &self, const node *curr) -> void {
                if (curr == nullptr) { return; }
                if (curr->l != nullptr) { self(self, curr->l); }
                if (curr->r != nullptr) { self(self, curr->r); }
                delete curr;
            };
            walk(walk, _root->l);
            walk(walk, _root->r);
            delete _root;
        }
    }
    void DSW(void) {
        if (_root == nullptr or _sz < 2) { return; }
        auto l_rotate = [this](node *a) -> node * {
            if (a == nullptr or a->r == nullptr) { return a; }
            node *b = a->r;
            a->r = b->l;
            if (b->l) { b->l->p = a; }
            b->p = a->p;
            if (a->p) {
                if (a->p->l == a) {
                    a->p->l = b;
                } else {
                    a->p->r = b;
                }
            } else {
                _root = b;
            }
            b->l = a;
            a->p = b;
            return b;
        };
        auto r_rotate = [this](node *a) -> node * {
            if (a == nullptr or a->l == nullptr) { return a; }
            node *b = a->l;
            a->l = b->r;
            if (b->r) { b->r->p = a; }
            b->p = a->p;
            if (a->p) {
                if (a->p->l == a) {
                    a->p->l = b;
                } else {
                    a->p->r = b;
                }
            } else {
                _root = b;
            }
            b->r = a;
            a->p = b;
            return b;
        };
        node *curr = _root;
        while (curr != nullptr) {
            if (curr->l != nullptr) {
                curr = r_rotate(curr);
            } else {
                curr = curr->r;
            }
        }
        auto compress = [&l_rotate, this](size_t count) -> void {
            node *scanner = _root;
            for (size_t i = 0; i < count and scanner != nullptr; i++) {
                scanner = l_rotate(scanner);
                scanner = scanner->r;
            }
        };
        size_t m = 1;
        while (m <= _sz) {
            m <<= 1;
        }
        m = (m >> 1) - 1;
        compress(_sz - m);
        while (m > 1) {
            m >>= 1;
            compress(m);
        }
    }
    size_t size(void) {
        return _sz;
    }
    size_t height(void) {
        return _height;
    }
    bool empty(void) {
        return _root == nullptr;
    }
    void insert(const T &n) {
        if (this->empty()) {
            _root = new node(n);
            _sz++;
        } else {
            if (_insert(n, _root)) { _sz++; }
        }
    }
    T leftmost(void) {
        if (_root == nullptr) { return 0; }
        node *curr = _root;
        while (curr->l) {
            curr = curr->l;
        }
        return curr->val;
    }
    T rightmost(void) {
        if (_root == nullptr) { return 0; }
        node *curr = _root;
        while (curr->r) {
            curr = curr->r;
        }
        return curr->val;
    }
    void erase(const T &n) {
        if (_root == nullptr) return;
        _erase(n, _root);
    }
    bool find(const T &val) {
        node *curr = _root;
        while (curr) {
            if (val == curr->val) { return true; }
            if (_op(val, curr->val)) {
                curr = curr->l;
            } else {
                curr = curr->r;
            }
        }
        return false;
    }
    vector<T> output(void) {
        vector<T> vec;
        vec.reserve(_sz);
        _in_order(_root, vec);
        return vec;
    }
    bool validate(void) {
        auto walk = [](const auto &self, const node *curr) -> bool {
            if (curr == nullptr) { return true; }
            if (curr->l) {
                if (not _op(curr->l->val, curr->val)) { return false; }
                if (not self(self, curr->l)) { return false; }
            }
            if (curr->r) {
                if (not _op(curr->val, curr->r->val)) { return false; }
                if (not self(self, curr->r)) { return false; }
            }
            return true;
        };
        return walk(walk, _root);
    }
};
static constexpr auto op = [](const auto &l, const auto &r) -> auto { return l <= r; };
using bst = binary_search_tree<long long, decltype(op), true, true>;
