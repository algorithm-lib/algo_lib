/*
    Algorithm: Monotone Chain / Convex Hull
    Author: Garzzza7
    Source: wikipedia
    Description:
    Status: Tested on: https://judge.yosupo.jp/problem/static_convex_hull
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>
using namespace std;

template <typename T = int>
struct point {
    T x, y;
    point(const T &x, const T &y)
        : x(x),
          y(y) {
    }
    point(void)
        : x(0),
          y(0) {
    }
    bool operator<(const point &p) const {
        return x < p.x or (x == p.x and y < p.y);
    }
    bool operator==(const point &p) const {
        return x == p.x and y == p.y;
    }
};

template <typename T = int, const bool allow_duplicates = false, const bool colinear = false>
vector<point<T>> convex_hull(vector<point<T>> points) {
    sort(points.begin(), points.end(), [](const point<T> &l, const point<T> &r) {
        if (l.x != r.x) { return l.x < r.x; }
        return l.y < r.y;
    });
    if constexpr (not allow_duplicates) {
        points.erase(unique(points.begin(), points.end()), points.end());
    }
    auto check = [](const point<T> &a, const point<T> &b, const point<T> &c) -> bool {
        auto res = (static_cast<T>(b.x) - a.x) * (static_cast<T>(c.y) - a.y) -
                   (static_cast<T>(b.y) - a.y) * (static_cast<T>(c.x) - a.x);
        if constexpr (colinear) { return res <= 0; }
        return res < 0;
    };
    size_t n = points.size();
    if (n <= 1) { return points; }
    vector<point<T>> hull(2 * n);

    long long k = 0;
    for (size_t i = 0; i < n; i++) {
        while (k >= 2 and check(hull[k - 2], hull[k - 1], points[i])) {
            k--;
        }
        hull[k++] = points[i];
    }
    long long t = k + 1;
    for (int i = (int) n - 2; i >= 0; i--) {
        while (k >= t and check(hull[k - 2], hull[k - 1], points[i])) {
            k--;
        }
        hull[k++] = points[i];
    }
    hull.resize(k - 1);
    return hull;
}

template <typename T = int>
long double convex_hull_circum(const vector<point<T>> &vec) {
    size_t n = vec.size();
    if (n <= 1) { return 0; }
    auto dist = [](const point<T> &a, const point<T> &b) -> long double {
        long double dx = static_cast<long double>(b.x) - a.x;
        long double dy = static_cast<long double>(b.y) - a.y;
        return sqrt(dx * dx + dy * dy);
    };
    long double res = 0;
    for (size_t i = 0; i < n; i++) {
        res += dist(vec[i], vec[(i + 1) % n]);
    }
    return res;
}
