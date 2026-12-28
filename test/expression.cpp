#include "../string/expression.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::string rpn = "3 5 2 * +";
        std::string expr = "( a + b * c - d ) / ( e + f )";
        int test_calc_rpn = 13;
        std::string test_expr_to_rpn = "a b c * + d - e f + /";
        assert(test_calc_rpn == calc_rpn(rpn));
        assert(expr_to_rpn(expr) == test_expr_to_rpn);
    }
    return 0;
}
