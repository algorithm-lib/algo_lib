#include "../string/lcs.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::string s1 = "aaaaa", s2 = "aabba";
        int test_res = 3;
        assert(test_res == lcs(s1, s2));
    }
    return 0;
}
