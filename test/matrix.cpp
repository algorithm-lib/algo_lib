#include "../linear_algebra/matrix.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        using mat = vector<vector<int>>;
        mat vec1 = {
            {1, 1, 1},
            {1, 1, 1},
            {1, 1, 1},
        };
        mat vec2 = {
            {2, 2, 2},
            {2, 2, 2},
            {2, 2, 2},
        };
        mat vec3 = {
            {1, 0, 1},
            {2, 1, 1},
            {0, 1, 1},
            {1, 1, 2},
        };
        mat vec4 = {
            {1, 2, 1},
            {2, 3, 1},
            {4, 2, 2},
        };
        mat vec5 = {
            {0, 0, 0},
            {0, 0, 0},
            {0, 0, 0},
            {0, 0, 0},
        };
        mat i = {
            {1, 0, 0},
            {0, 1, 0},
            {0, 0, 1},
        };
        mat tt = {
            {0, 0, 1},
            {0, 1, 0},
            {1, 0, 0},
        };

        matrix m1(vec1);
        matrix m2(vec2);
        matrix m3(vec3);
        matrix m4(vec4);
        matrix m5(vec5);
        // trying to fire as much asserts as possible
        m1 = m2 + m1;
        m1 += m2;
        m5 = m3 * m4;
        m3 *= m4;
        m1 *= 10;
        m5.transpose();
    }
    return 0;
}
