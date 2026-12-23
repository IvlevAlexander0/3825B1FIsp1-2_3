#pragma once

#include "TStack.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class TPostfix {
private:
    struct TokPos {
        std::string op;
        size_t i;
    };

    std::string expr;
    std::string post_str;
    std::vector<std::string> tokens;
    std::vector<std::string> vars;

    static int prio(const std::string& op) {
        if (op == "(") return 0;
        if (op == "+" || op == "-") return 1;
        if (op == "*" || op == "/") return 2;
        if (op == "u-" || op == "sin") return 3;
        return -1;
    }

    static bool is_op(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/';
    }

    static bool is_digit(char c) {
        return c >= '0' && c <= '9';
    }

    static bool is_alpha(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    }

    static std::string err_at(const std::string& msg, size_t pos) {
        return msg + " (pos " + std::to_string(pos) + ")";
    }

    // перевод в опз с проверкой синтаксиса
    void parse() {
        tokens.clear();
        vars.clear();
        post_str.clear();

        if (expr.empty()) {
            throw std::invalid_argument(err_at("Empty expression", 0));
        }

        TStack<TokPos> st;
        bool need_val = true;
        size_t i = 0;

        while (i < expr.size()) {
            char c = expr[i];

            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                ++i;
                continue;
            }

            if (is_digit(c) || c == '.') {
                if (!need_val) {
                    throw std::invalid_argument(err_at("Unexpected number", i));
                }
                size_t start = i;
                bool dot = false;
                bool digit = false;
                while (i < expr.size()) {
                    char ch = expr[i];
                    if (is_digit(ch)) {
                        digit = true;
                        ++i;
                    }
                    else if (ch == '.' && !dot) {
                        dot = true;
                        ++i;
                    }
                    else {
                        break;
                    }
                }
                if (!digit) {
                    throw std::invalid_argument(err_at("Invalid number", start));
                }
                tokens.push_back(expr.substr(start, i - start));
                need_val = false;
                continue;
            }

            if (is_alpha(c)) {
                if (!need_val) {
                    throw std::invalid_argument(err_at("Unexpected identifier", i));
                }
                size_t start = i;
                while (i < expr.size() && (is_alpha(expr[i]) || is_digit(expr[i]))) {
                    ++i;
                }
                std::string name = expr.substr(start, i - start);
                if (name == "sin") {
                    if (i >= expr.size() || expr[i] != '(') {
                        throw std::invalid_argument(err_at("Expected '(' after sin", i));
                    }
                    TokPos item;
                    item.op = "sin";
                    item.i = start;
                    st.push(item);
                }
                else {
                    tokens.push_back(name);
                    bool seen = false;
                    for (size_t k = 0; k < vars.size(); ++k) {
                        if (vars[k] == name) {
                            seen = true;
                            break;
                        }
                    }
                    if (!seen) vars.push_back(name);
                    need_val = false;
                }
                continue;
            }

            if (c == '(') {
                if (!need_val) {
                    throw std::invalid_argument(err_at("Unexpected '('", i));
                }
                TokPos item;
                item.op = "(";
                item.i = i;
                st.push(item);
                ++i;
                continue;
            }

            if (c == ')') {
                if (need_val) {
                    throw std::invalid_argument(err_at("Expected operand before ')'", i));
                }
                while (!st.empty() && st.top().op != "(") {
                    tokens.push_back(st.top().op);
                    st.pop();
                }
                if (st.empty()) {
                    throw std::invalid_argument(err_at("Unmatched ')'", i));
                }
                st.pop();
                if (!st.empty() && st.top().op == "sin") {
                    tokens.push_back("sin");
                    st.pop();
                }
                ++i;
                continue;
            }

            if (is_op(c)) {
                if (c == '-' && need_val) {
                    TokPos item;
                    item.op = "u-";
                    item.i = i;
                    st.push(item);
                }
                else {
                    if (need_val) {
                        throw std::invalid_argument(err_at("Unexpected operator", i));
                    }
                    std::string op(1, c);
                    while (!st.empty() && prio(st.top().op) >= prio(op)) {
                        tokens.push_back(st.top().op);
                        st.pop();
                    }
                    TokPos item;
                    item.op = op;
                    item.i = i;
                    st.push(item);
                    need_val = true;
                }
                ++i;
                continue;
            }

            throw std::invalid_argument(err_at("Invalid character", i));
        }

        while (!st.empty()) {
            if (st.top().op == "(") {
                throw std::invalid_argument(err_at("Unmatched '('", st.top().i));
            }
            tokens.push_back(st.top().op);
            st.pop();
        }

        if (need_val) {
            throw std::invalid_argument(err_at("Expected operand at end", expr.size()));
        }

        for (size_t k = 0; k < tokens.size(); ++k) {
            if (k > 0) post_str += ' ';
            post_str += tokens[k];
        }
    }

public:
    explicit TPostfix(const std::string& s) : expr(s) {
        parse();
    }

    const std::string& getInfix() const { return expr; }
    const std::string& getPostfix() const { return post_str; }
    const std::vector<std::string>& getVars() const { return vars; }

    double evalWithVars(const std::vector<std::pair<std::string, double>>& vals) const {
        TStack<double> st;

        for (size_t i = 0; i < tokens.size(); ++i) {
            const std::string& t = tokens[i];

            if (t == "u-") {
                double x = st.top();
                st.pop();
                st.push(-x);
            }
            else if (t == "sin") {
                double x = st.top();
                st.pop();
                st.push(std::sin(x));
            }
            else if (t.size() == 1 && is_op(t[0])) {
                double b = st.top();
                st.pop();
                double a = st.top();
                st.pop();

                if (t == "+") st.push(a + b);
                else if (t == "-") st.push(a - b);
                else if (t == "*") st.push(a * b);
                else {
                    if (b == 0.0) throw std::domain_error("Division by zero");
                    st.push(a / b);
                }
            }
            else if (is_digit(t[0]) || t[0] == '.') {
                st.push(std::stod(t));
            }
            else {
                bool ok = false;
                for (size_t j = 0; j < vals.size(); ++j) {
                    if (vals[j].first == t) {
                        st.push(vals[j].second);
                        ok = true;
                        break;
                    }
                }
                if (!ok) throw std::runtime_error("Missing variable: " + t);
            }
        }

        if (st.size() != 1) throw std::runtime_error("Invalid postfix expression");
        return st.top();
    }

    double evalFromStream(std::istream& in = std::cin, std::ostream& out = std::cout) const {
        std::vector<std::pair<std::string, double>> vals;

        for (size_t i = 0; i < vars.size(); ++i) {
            std::string raw;
            out << "Enter " << vars[i] << ": ";
            if (!(in >> raw)) {
                throw std::runtime_error("Invalid input for " + vars[i]);
            }

            size_t parsed = 0;
            double v = 0.0;
            try {
                v = std::stod(raw, &parsed);
            }
            catch (...) {
                throw std::runtime_error("Invalid input for " + vars[i]);
            }
            if (parsed != raw.size()) {
                throw std::runtime_error("Invalid input for " + vars[i]);
            }

            vals.push_back(std::make_pair(vars[i], v));
        }

        return evalWithVars(vals);
    }
};