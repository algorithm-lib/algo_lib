#include "../data_structure/segment_tree.hpp"

#include <cassert>
#include <numeric>

int main(void) {
    // test 1
    {
        std::size_t n = 8;
        std::vector<long long> vec = {0, 1, 2, 3, 4, 5, 6, 7};
        segtree st(n);
        st.build(vec);
        assert(st.query(0, n) == std::accumulate(vec.begin(), vec.end(), 0LL));
        // TODO: enhance
    }
    return 0;
}
