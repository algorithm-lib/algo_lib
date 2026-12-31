/*
    Algorithm: Monotonic Queue / Sliding Window
    Author: Garzzza7
    Source: the Internet
    Description:
    Status: Tested on: https://www.spoj.com/problems/ARRAYSUB/ ,
                       https://atcoder.jp/contests/awc0001/tasks/awc0001_e
    Complexity:
    Remarks:
*/
#include <deque>
using namespace std;

template <typename T, typename OP>
struct monotonic_queue {
   private:
    deque<T> _dq;
    static constexpr OP _op{};

   public:
    void push(const T &v) {
        while (not _dq.empty() and _op(_dq.back(), v)) {
            _dq.pop_back();
        }
        _dq.push_back(v);
    }

    T top(void) {
        return _dq.front();
    }

    void pop(const T &v) {
        if (v == _dq.front()) { _dq.pop_front(); }
    }

    void pop(void) {
        _dq.pop_front();
    }
};
constexpr auto op = [](const auto &l, const auto &r) -> bool { return l < r; };
using mono_queue = monotonic_queue<int, decltype(op)>;
