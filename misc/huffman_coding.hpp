/*
    Algorithm: Huffman coding
    Author: Garzzza7
    Source:
    Description:
    Status:
    Complexity:
    Remarks:
*/
#include <map>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// FIXME: for strings consisting of 1 letter it decodes them into a single letter string

struct huffman {
   private:
    struct _node_type {
        int num;
        char c;
        _node_type *left, *right, *p;
        _node_type(int num)
            : num(num),
              c(' '),
              left(nullptr),
              right(nullptr),
              p(nullptr) {
        }
        _node_type(char c, int num)
            : num(num),
              c(c),
              left(nullptr),
              right(nullptr),
              p(nullptr) {
        }
    };
    using node = _node_type;
    constexpr static auto cmp = [](node *a, node *b) { return a->num > b->num; };
    using pq = priority_queue<node *, vector<node *>, decltype(cmp)>;

   public:
    map<char, string> calculate_mapping(const string &s) {
        node *root = nullptr;
        pq q;
        {
            unordered_map<char, int> cnt;
            for (const auto &c : s) {
                cnt[c]++;
            }
            for (const auto &[f, s] : cnt) {
                node *new_node = new node(f, s);
                q.push(new_node);
            }
            while (not q.empty()) {
                node *small = q.top();
                q.pop();
                if (q.empty()) {
                    root = small;
                    break;
                }
                node *big = q.top();
                q.pop();
                node *p = new node(small->num + big->num);
                p->left = big;
                p->right = small;
                q.push(p);
            }
        }
        map<char, string> res;
        auto dfs = [&res](const auto &self, node *ver, const string &code) -> void {
            if (ver == nullptr) { return; }
            if (ver->c != ' ') {
                res[ver->c] = code;
                delete ver;
                return;
            }
            self(self, ver->left, code + "0");
            self(self, ver->right, code + "1");
            delete ver;
        };
        dfs(dfs, root, "");
        return res;
    }

    string encode(const string &s, map<char, string> mapping = {}) {
        if (mapping.empty()) { mapping = calculate_mapping(s); }
        string res;
        for (const auto &c : s) {
            res += mapping[c];
        }
        return res;
    }

    string decode(const string &s, const map<char, string> &mapping) {
        string res, tmp;
        map<string, char> rev_mapping;
        for (const auto &[f, s] : mapping) {
            rev_mapping[s] = f;
        }
        for (const auto &c : s) {
            tmp.push_back(c);
            if (rev_mapping.contains(tmp)) {
                res += rev_mapping[tmp];
                tmp.clear();
            }
        }
        if (rev_mapping.contains(tmp)) {
            res += rev_mapping[tmp];
            tmp.clear();
        }
        return res;
    }
};
