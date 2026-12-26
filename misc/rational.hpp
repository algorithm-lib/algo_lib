/*
    Algorithm: Rational Number class
    Author: Garzzza7
    Source: common knowledge
    Description:
    Status: untested but seems fine
    Complexity:
    Remarks:
*/
#include <cassert>
#include <iostream>
using namespace std;

template <typename T = int>
struct rational {
   private:
    inline T _gcd(T a, T b) {
        while (b) {
            a %= b;
            auto tmp = a;
            a = b;
            b = tmp;
        }
        return a;
    }
    inline T _lcm(T a, T b) {
        return a / _gcd(a, b) * b;
    }
    inline T _binpow(T a, T b) {
        T res = 1;
        while (b > 0) {
            if (b & 1) res = res * a;
            a = a * a;
            b >>= 1;
        }
        return res;
    }

   public:
    using rat = rational<T>;
    T num{}, denum{};

    rational(const T &num, const T &denum)
        : num(num),
          denum(denum) {
        assert(not(denum == 0));
    };

    void reduce(void) {
        auto g = _gcd(num, denum);
        num /= g;
        denum /= g;
    }

    void lcm(const rat &r) {
        num = _lcm(num, r.num);
        denum = _gcd(denum, r.denum);
    }

    void gcd(const rat &r) {
        auto &&a = num;
        auto &&b = denum;
        auto &&c = r.num;
        auto &&d = r.denum;
        num = _gcd(a * d, c * b);
        denum = b * d;
    }

    void flip(void) {
        auto tmp = num;
        num = denum;
        denum = tmp;
        assert(not(denum == 0));
    }

    void inverse(void) {
        num *= -1;
    }

    void expo(const T &n) {
        if (n >= 0) {
            num = _binpow(num, n);
            denum = _binpow(denum, n);
        } else {
            flip();
            num = _binpow(num, n * -1);
            denum = _binpow(denum, n * -1);
        }
    }

    // operators

    friend rat operator+(const rat &lhs, const rat &rhs) {
        auto &&a = lhs.num;
        auto &&b = lhs.denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        rat ret(a * d + b * c, b * d);
        return ret;
    }

    rat &operator+=(const rat &rhs) {
        auto &&a = this->num;
        auto &&b = this->denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        *this = rat(a * d + b * c, b * d);
        return *this;
    }

    friend rat operator-(const rat &lhs, const rat &rhs) {
        auto &&a = lhs.num;
        auto &&b = lhs.denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        rat ret(a * d - b * c, b * d);
        return ret;
    }

    rat &operator-=(const rat &rhs) {
        auto &&a = this->num;
        auto &&b = this->denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        *this = rat(a * d - b * c, b * d);
        return *this;
    }

    friend rat operator*(const rat &lhs, const rat &rhs) {
        auto &&a = lhs.num;
        auto &&b = lhs.denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        rat ret(a * c, b * d);
        return ret;
    }

    rat &operator*=(const rat &rhs) {
        auto &&a = this->num;
        auto &&b = this->denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        *this = rat(a * c, b * d);
        return *this;
    }

    friend rat operator/(const rat &lhs, const rat &rhs) {
        auto &&a = lhs.num;
        auto &&b = lhs.denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        assert(not(c == 0));
        rat ret(a * d, b * c);
        return ret;
    }

    rat &operator/=(const rat &rhs) {
        auto &&a = this->num;
        auto &&b = this->denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        assert(not(c == 0));
        *this = rat(a * d, b * c);
        return *this;
    }

    bool operator==(const rat &rhs) const {
        return this->num == rhs.num and this->denum == rhs.denum;
    }

    bool operator<(const rat &rhs) const {
        auto &&a = this->num;
        auto &&b = this->denum;
        auto &&c = rhs.num;
        auto &&d = rhs.denum;
        return a * d < b * c;
    }

    friend ostream &operator<<(ostream &out, const rat &n) {
        return out << n.num << " " << n.denum;
    }
};
