#include "../data_structure/sparse_table.hpp"

#include <cassert>
#include <numeric>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<long long> vec = {2, 10, 1, 100};
        RMQ rmq(vec);
        SUM sum(vec);
        assert(sum.query_nonindempotent(0, vec.size()) ==
               std::accumulate(vec.begin(), vec.end(), 0LL));
        assert(rmq.query(0, 1) == 2);
        assert(rmq.query(0, 2) == 2);
        assert(rmq.query(0, 3) == 1);
        assert(rmq.query(0, 4) == 1);
        assert(rmq.query(1, 2) == 10);
        assert(rmq.query(1, 3) == 1);
        assert(rmq.query(1, 4) == 1);
        assert(rmq.query(2, 3) == 1);
        assert(rmq.query(2, 4) == 1);
        assert(rmq.query(3, 4) == 100);
    }
    return 0;
}
