/*
    Algorithm: Basic expression parsing , shunting yard , reverse Polish notation
    Author: Garzzza7
    Source: the Internet
    Description:
    Status: Untested by seems fine
    Complexity:
    Remarks: These functions onley work on valid expressions ,
    TODO: add a way to validate an expression
*/
#include <stack>
#include <string>
#include <vector>
using namespace std;

template <typename T = long long>
T calc_rpn(const string &s) {
    using str = string;
    auto parse = [](const str &s) -> vector<str> {
        vector<str> res;
        str tmp;
        for (const auto &c : s) {
            if (c == ' ') {
                if (not tmp.empty()) {
                    res.push_back(tmp);
                    tmp.clear();
                }
                continue;
            } else if (c == '(' or c == ')' or c == '+' or c == '-' or c == '*' or c == '/' or
                       c == '^') {
                if (not tmp.empty()) {
                    res.push_back(tmp);
                    tmp.clear();
                }
                res.emplace_back(1, c);
            } else {
                tmp.push_back((char) c);
            }
        }
        if (not tmp.empty()) {
            res.push_back(tmp);
            tmp.clear();
        }
        return res;
    };
    auto is_numeric = [](const str &s) -> bool {
        for (const auto &c : s)
            if (c < '0' or c > '9') return false;
        return true;
    };
    const auto vec = parse(s);
    stack<T> stack;
    for (const auto &v : vec) {
        if (is_numeric(v)) {
            stack.push(stoll(v));
        } else {
            auto p1 = stack.top();
            stack.pop();
            auto p2 = stack.top();
            stack.pop();
            if (v == "+") {
                p1 += p2;
            } else if (v == "-") {
                p1 -= p2;
            } else if (v == "*") {
                p1 *= p2;
            } else if (v == "/") {
                p1 /= p2;
            }
            stack.push(p1);
        }
    }
    return stack.top();
}

string expr_to_rpn(const string &expr) {
    using str = string;
    str res;
    auto parse = [](const str &s) -> vector<str> {
        vector<str> res;
        str tmp;
        for (const auto &c : s) {
            if (c == ' ') {
                if (not tmp.empty()) {
                    res.push_back(tmp);
                    tmp.clear();
                }
                continue;
            } else if (c == '(' or c == ')' or c == '+' or c == '-' or c == '*' or c == '/' or
                       c == '^') {
                if (not tmp.empty()) {
                    res.push_back(tmp);
                    tmp.clear();
                }
                res.emplace_back(1, c);
            } else {
                tmp.push_back((char) c);
            }
        }
        if (not tmp.empty()) {
            res.push_back(tmp);
            tmp.clear();
        }
        return res;
    };
    auto prio = [](const str &s) -> int {
        if (s == "+") { return 1; }
        if (s == "-") { return 1; }
        if (s == "*") { return 2; }
        if (s == "/") { return 2; }
        if (s == "^") { return 3; }
        return 0;
    };
    auto is_op = [](const str &s) -> bool {
        return s == "+" or s == "-" or s == "*" or s == "/" or s == "^";
    };
    const auto vec = parse(expr);
    stack<str> stack;
    for (const auto &v : vec) {
        if (v == "(") {
            stack.emplace("(");
        } else if (v == ")") {
            while (stack.top() != "(") {
                res += stack.top();
                res += " ";
                stack.pop();
            }
            stack.pop();
        } else if (is_op(v)) {
            while (not stack.empty()) {
                if (prio(v) == 3 or (prio(v) > prio(stack.top()))) break;
                res += stack.top();
                res += " ";
                stack.pop();
            }
            stack.push(v);
        } else {
            res += v;
            res += " ";
        }
    }
    while (not stack.empty()) {
        res += stack.top();
        res += " ";
        stack.pop();
    }
    res.pop_back();
    return res;
}
