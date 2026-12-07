/*
    Algorithm: Graham Scan / Convex Hull
    Author: Jan
    Source:
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <vector>
using namespace std;

struct vec2 {
    long long x{};
    long long y{};
};

vec2 operator-(const vec2 &lhs, const vec2 &rhs) {
    return {.x = lhs.x - rhs.x, .y = lhs.y - rhs.y};
}

long long len2(const vec2 &v) {
    return v.x * v.x + v.y * v.y;
}

long long cross(const vec2 &lhs, const vec2 &rhs) {
    return lhs.x * rhs.y - lhs.y * rhs.x;
}

vector<vec2> graham_scan(vector<vec2> &points) {
    vec2 first = *min_element(points.begin(), points.end(), [](const vec2 &lhs, const vec2 &rhs) {
        return lhs.y < rhs.y or (lhs.y == rhs.y and lhs.x < rhs.x);
    });
    sort(points.begin(), points.end(), [&](const vec2 &lhs, const vec2 &rhs) {
        auto a = lhs - first;
        auto b = rhs - first;
        auto c = cross(a, b);
        return c > 0 or (c == 0 and len2(a) < len2(b));
    });
    vector<vec2> hull;
    for (const auto &p : points) {
        while (hull.size() >= 2 &&
               cross(p - hull.back(), hull.back() - hull[hull.size() - 2]) >= 0) {
            hull.pop_back();
        }
        hull.push_back(p);
    }
    return hull;
}
