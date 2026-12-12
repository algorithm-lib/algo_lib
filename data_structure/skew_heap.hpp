/*
    Algorithm: Skew Heap / Mergable Leftist heap variant
    Author: Garzzza7
    Source: wikipedia
    Description: mergable heap
    Status: Untested
    Complexity:
    Remarks:
*/
#include <utility>
using namespace std;

template <typename T, typename OP, bool run_destructor>
struct skew_heap_t {
   private:
    struct _node_t {
        T val;
        _node_t *l{nullptr}, *r{nullptr};
        _node_t(T v)
            : val(v) {
        }
    };
    using node = _node_t;
    static constexpr OP _op{};
    size_t _size{0};

    node *_merge(node *a, node *b) {
        if (a == nullptr) return b;
        if (b == nullptr) return a;
        if (_op(b->val, a->val)) swap(a, b);
        swap(a->l, a->r);
        a->l = _merge(b, a->l);
        return a;
    }

   public:
    node *root{nullptr};
    skew_heap_t(void) = default;
    ~skew_heap_t(void) {
        if constexpr (run_destructor) { this->clear(); }
    }
    void clear(void) {
        if (root == nullptr) return;
        auto post_order = [&](const auto &self, node *curr) -> void {
            if (curr->l) self(self, curr->l);
            if (curr->r) self(self, curr->r);
            delete curr;
        };
        post_order(post_order, root);
    }
    bool empty(void) {
        return root == nullptr;
    }
    void insert(T v) {
        root = _merge(root, new node(v));
        _size++;
    }
    T top(void) {
        if (root == nullptr) {
            // TODO: throw an error?
            return -2137;
        }
        return root->val;
    }
    void pop(void) {
        if (root == nullptr) return;
        node *tmp = root;
        root = _merge(root->l, root->r);
        delete tmp;
        _size--;
    }
    void merge(skew_heap_t &s) {
        if (s.empty()) return;
        root = _merge(root, s.root);
        s.root = nullptr;
    }
    friend skew_heap_t merge(skew_heap_t &s1, skew_heap_t &s2) {
        skew_heap_t res;
        res.merge(s1);
        res.merge(s2);
        return res;
    }
    size_t &size(void) {
        return _size;
    }
};
constexpr auto min_op = [](const auto &l, const auto &r) -> auto { return l < r; };
constexpr auto max_op = [](const auto &l, const auto &r) -> auto { return l > r; };
using min_skew_heap = skew_heap_t<long long, decltype(min_op), true>;
using max_skew_heap = skew_heap_t<long long, decltype(max_op), true>;
