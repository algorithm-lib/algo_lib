#include "../misc/rational.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        rational r1(4, 6);
        rational r2(5, 7);
        r1.reduce();
        assert(r1.num == 2 and r1.denum == 3);
        auto r3 = r1 + r2;
        auto r4 = r1 - r2;
        auto r5 = r1 * r2;
        auto r6 = r1 / r2;
        assert(r1.num == 2 and r1.denum == 3);
        assert(r3.num == 29 and r3.denum == 21);
        assert(r4.num == -1 and r4.denum == 21);
        assert(r5.num == 10 and r5.denum == 21);
        assert(r6.num == 14 and r6.denum == 15);
        assert(not(r1 == r2));
        assert(r1 == r1);
        r1.expo(4);
        assert(r1.num == 16 and r1.denum == 81);
        r1.expo(-4);
        r1.reduce();
        assert(r1.num == 43046721 and r1.denum == 65536);
    }
    return 0;
}
