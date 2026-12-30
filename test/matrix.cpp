#include "../linear_algebra/matrix.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    using mat = std::vector<std::vector<int>>;
    // test 1
    {
        matrix<int> m_zero(2, 3);
        assert(m_zero.n == 2 and m_zero.m == 3);
        assert(not m_zero.is_square());
        assert(m_zero == matrix<int>(mat{
                             {0, 0, 0},
                             {0, 0, 0},
                         }));
        matrix<int> m_sq(2, 2);
        assert(m_sq.is_square());
        mat data = {
            {1, 2},
            {3, 4},
        };
        matrix<int> orig(data);
        matrix<int> copy(orig);
        assert(copy == orig);
        assert(copy.n == 2 and copy.m == 2);
        matrix<int> moved(std::move(copy));
        assert(moved == orig);
        assert(copy.n == 0 and copy.m == 0);
    }
    // test 2
    {
        matrix<int> m1(mat{
            {1, 1, 1},
            {1, 1, 1},
            {1, 1, 1},
        });
        matrix<int> m2(mat{
            {2, 2, 2},
            {2, 2, 2},
            {2, 2, 2},
        });
        matrix<int> sum = m1 + m2;
        assert(sum == matrix<int>(mat{
                          {3, 3, 3},
                          {3, 3, 3},
                          {3, 3, 3},
                      }));
        m1 += m2;
        assert(m1 == sum);
        m1 *= 10;
        assert(m1 == matrix<int>(mat{
                         {30, 30, 30},
                         {30, 30, 30},
                         {30, 30, 30},
                     }));
        m1 = m1;
        assert(m1 == matrix<int>(mat{
                         {30, 30, 30},
                         {30, 30, 30},
                         {30, 30, 30},
                     }));
    }
    // test 3
    {
        matrix<int> m3(mat{
            {1, 0, 1},
            {2, 1, 1},
            {0, 1, 1},
            {1, 1, 2},
        });
        matrix<int> m4(mat{
            {1, 2, 1},
            {2, 3, 1},
            {4, 2, 2},
        });
        matrix<int> expected(mat{
            {5, 4, 3},
            {8, 9, 5},
            {6, 5, 3},
            {11, 9, 6},
        });
        matrix<int> prod = m3 * m4;
        assert(prod == expected);
        assert(prod.n == 4 and prod.m == 3);
        m3 *= m4;
        assert(m3 == expected);
        assert(m3.n == 4 and m3.m == 3);
        matrix<int> id(mat{
            {1, 0, 0},
            {0, 1, 0},
            {0, 0, 1},
        });
        assert((m4 * id) == m4);
        assert((id * m4) == m4);
    }
    // test 4
    {
        mat raw = {
            {1, 2, 3},
            {4, 5, 6},
        };
        mat raw_T = {
            {1, 4},
            {2, 5},
            {3, 6},
        };
        matrix<int> m(raw);
        assert(not m.is_transposed);
        m.transpose();
        assert(m == matrix<int>(raw_T));
        assert(m.n == 3 and m.m == 2);
        assert(m.is_transposed);
        m.transpose();
        assert(m == matrix<int>(raw));
        assert(m.n == 2 and m.m == 3);
        assert(not m.is_transposed);
    }
    // test 5
    {
        matrix<int> base(mat{
            {1, 1},
            {1, 0},
        });
        matrix<int> m0 = base;
        m0.expo(0);
        assert(m0 == matrix<int>(mat{
                         {1, 0},
                         {0, 1},
                     }));
        matrix<int> m1 = base;
        m1.expo(1);
        assert(m1 == base);
        matrix<int> m5 = base;
        m5.expo(5);
        assert(m5 == matrix<int>(mat{
                         {8, 5},
                         {5, 3},
                     }));
    }
    // test 6
    {
        matrix<double> d1(std::vector<std::vector<double>>{
            {0.5, 1.5},
            {2.0, -1.0},
        });
        d1 *= 2.0;
        assert(d1 == matrix<double>(std::vector<std::vector<double>>{
                         {1.0, 3.0},
                         {4.0, -2.0},
                     }));
    }

    return 0;
}
