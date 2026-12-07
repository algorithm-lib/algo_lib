#include "../string/trie.hpp"

#include <cassert>

int main(void) {
    // test 1
    {
        trie trie;
        trie.insert("gabgabgabgabgab");
        trie.insert("dziekan");
        trie.insert("orzech");
        assert(trie.search("dziekan"));
        assert(trie.starts_with_pref("gab"));
        assert(trie.starts_with_pref("dziek"));
        assert(not trie.starts_with_pref("apple"));
        assert(not trie.search("gabgab"));
        assert(not trie.search("asd"));
    }
    return 0;
}
