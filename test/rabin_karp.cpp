#include "../string/rabin_karp.hpp"

#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::string text = "abababbab", pattern = "ab";
        auto ids = rabin_karp(text, pattern);
        std::vector<std::size_t> test_ids = {0, 2, 4, 7};
        assert(ids == test_ids);
    }
    return 0;
}
