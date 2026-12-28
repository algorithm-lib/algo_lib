#include "../string/z_function.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        const std::string s1 = "aaaasdfaaafsafaaaafdsfaaasdfaaaasdfaaa";
        const std::string s2 = "ACBACDACBACBACDA";
        const std::vector<std::size_t> test_zfun1 = {38, 3, 2,  1, 0, 0, 0, 3, 2, 1, 0, 0, 1,
                                                     0,  4, 3,  2, 1, 0, 0, 0, 0, 3, 2, 1, 0,
                                                     0,  0, 10, 3, 2, 1, 0, 0, 0, 3, 2, 1};
        const std::vector<std::size_t> test_zfun2 = {16, 0, 0, 2, 0, 0, 5, 0,
                                                     0,  7, 0, 0, 2, 0, 0, 1};
        auto zfun1 = z_function(s1);
        auto zfun2 = z_function(s2);
        assert(zfun1 == test_zfun1);
        assert(zfun1 == test_zfun1);
    }

    return 0;
}
