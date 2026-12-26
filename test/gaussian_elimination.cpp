#include "../linear_algebra/gaussian_elimination.hpp"

#include <cassert>

int main(void) {
    // test 1
    {
        std::vector<std::vector<int>> matrix = {
            {3, 1, 4},
            {1, 5, 9},
            {2, 6, 5},
        };
        auto gauss = gaussian_elimination(matrix, 998244353);
        assert(gauss == 998244263);
    }
    return 0;
}
