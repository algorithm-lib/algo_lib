#include "../string/aho_corasick.hpp"

#include <cassert>

int main(void) {
    // test 1
    {
        aho_corasick<26, 'a'> AC;
        const std::vector<std::string> test_strings = {"aaa", "a", "aa", "aaaaa", "a"};
        const std::vector<std::pair<int, int>> test_parent_suffix_link = {
            {0, 0}, {1, 1}, {2, 2}, {3, 3}, {4, 4},
        };
        const std::vector<int> test_search_string = {3, 1, 2, 5, 1};

        for (const auto &s : test_strings) {
            AC.insert(s);
        }

        AC.build();
        assert(AC.nodes.size() == 6);

        for (std::size_t i = 1, j = 0; i < AC.nodes.size(); i++, j++) {
            assert(AC.nodes[i].parent == test_parent_suffix_link[j].first);
            assert(AC.nodes[i].suffix_link == test_parent_suffix_link[j].second);
        }

        for (std::size_t i = 0; i < test_strings.size(); i++) {
            assert(AC.search_string(test_strings[i]) == test_search_string[i]);
        }
    }

    return 0;
}
