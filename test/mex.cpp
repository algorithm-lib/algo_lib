#include "../misc/mex.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        int test_mex = 5;
        std::vector<int> vec = {0, 1, 3, 2, 4, 19};
        assert(test_mex == mex(vec));
    }
    return 0;
}
