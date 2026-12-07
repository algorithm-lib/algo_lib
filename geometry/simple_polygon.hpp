/*
    Algorithm: Simple Polygon
    Author: Garzzza7
    Source: the Internet
    Description:
    Status: Shoelace tested on: https://solve.edu.pl/problem/pole-wielokata , rest is untested
    Complexity:
    Remarks:
*/
#include <cstdlib>
#include <vector>
using namespace std;

template <typename T = int>
struct simple_polygon {
   private:
    template <typename TT = T>
    struct _point_type {
        T x, y;
        _point_type(void)
            : x(0),
              y(0) {
        }
        _point_type(T x, T y)
            : x(x),
              y(y) {
        }
        _point_type(const pair<T, T> &p)
            : x(p.first),
              y(p.second) {
        }
        bool operator<(const _point_type &p) const {
            return x < p.x or (x == p.x and y < p.y);
        }
        bool operator>(const _point_type &p) const {
            return x > p.x or (x == p.x and y > p.y);
        }
        bool operator==(const _point_type &p) const {
            return x == p.x and y == p.y;
        }
    };
    using point = _point_type<T>;
    vector<point> _points;
    int _check(const point &curr, const point &l, const point &r) {
        return (l.x - curr.x) * (r.y - curr.y) - (l.y - curr.y) * (r.x - curr.x);
    };

   public:
    simple_polygon(const vector<point> &points)
        : _points(points) {
    }
    simple_polygon(const vector<pair<T, T>> &vec) {
        for (const auto &[f, s] : vec) {
            _points.push_back(point(f, s));
        }
    }
    long double area(void) {
        long double res = 0.0;
        int n = (int) _points.size();
        // shoelace formula
        for (int i = 0; i < n; i++) {
            int j = (i + 1) % n;
            res += static_cast<long double>(_points[i].x) * _points[j].y -
                   static_cast<long double>(_points[i].y) * _points[j].x;
        }
        return abs(res) / 2.0;
    }
    void add(const pair<T, T> &p) {
        _points.push_back(point(p));
    }
    void add(T x, T y) {
        _points.push_back(point(x, y));
    }
    void add(const point &p) {
        _points.push_back(p);
    }
    const vector<point> &points(void) {
        return _points;
    }
    void sort(void) {
        // same sort as in convex hull
        sort(_points.begin(), _points.end(), [](const point &l, const point &r) -> bool {
            if (l.x != r.x) { return l.x < r.x; }
            return l.y < r.y;
        });
    }
    // TODO: verify
    bool is_ccw() {
        return _check(_points[0], _points[0], _points[0]) > 0;
    }
};
