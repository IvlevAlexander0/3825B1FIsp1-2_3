#include "pch.h"
#include "../Laba3/TStack.h"
#include "../Laba3/TPostfix.h"
#include <cmath>
#include <sstream>

TEST(TStackTest, empty_init) {
    TStack<int> s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(TStackTest, zero_cap_push) {
    TStack<int> s(0);
    s.push(7);
    EXPECT_EQ(s.size(), 1u);
    EXPECT_EQ(s.top(), 7);
}

TEST(TStackTest, push_top) {
    TStack<int> s(2);
    s.push(10);
    EXPECT_EQ(s.top(), 10);
    s.push(20);
    EXPECT_EQ(s.size(), 2u);
    EXPECT_EQ(s.top(), 20);
}

TEST(TStackTest, grow_on_push) {
    TStack<int> s(2);
    s.push(1);
    s.push(2);
    s.push(3);
    s.push(4);
    EXPECT_EQ(s.size(), 4u);
    EXPECT_EQ(s.top(), 4);
}

TEST(TStackTest, pop_one) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.pop();
    EXPECT_EQ(s.size(), 1u);
    EXPECT_EQ(s.top(), 1);
}

TEST(TStackTest, top_empty_err) {
    TStack<int> s;
    EXPECT_THROW(s.top(), std::underflow_error);
}

TEST(TStackTest, pop_empty_err) {
    TStack<int> s;
    EXPECT_THROW(s.pop(), std::underflow_error);
}

TEST(TStackTest, clear_stack) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.clear();
    EXPECT_TRUE(s.empty());
    EXPECT_THROW(s.top(), std::underflow_error);
}

TEST(TStackTest, copy_ctor) {
    TStack<int> a;
    a.push(1);
    a.push(2);
    TStack<int> b(a);
    b.pop();
    b.push(99);
    EXPECT_EQ(a.top(), 2);
    EXPECT_EQ(b.top(), 99);
}

TEST(TStackTest, assign_op) {
    TStack<int> a;
    a.push(5);
    a.push(6);
    TStack<int> b;
    b.push(1);
    b = a;
    EXPECT_TRUE(a == b);
}

TEST(TStackTest, self_assign) {
    TStack<int> s;
    s.push(3);
    TStack<int>* p = &s;
    s = *p;
    EXPECT_EQ(s.top(), 3);
}

TEST(TStackTest, eq_neq) {
    TStack<int> a;
    TStack<int> b;
    a.push(1);
    b.push(1);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    b.push(2);
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST(TPostfixTest, infix_getter) {
    TPostfix p("  2 + x ");
    EXPECT_EQ(p.getInfix(), "  2 + x ");
}

TEST(TPostfixTest, prio_check) {
    TPostfix p("2 + 3 * 4 - 10 / 2");
    EXPECT_EQ(p.getPostfix(), "2 3 4 * + 10 2 / -");
}

TEST(TPostfixTest, parens_check) {
    TPostfix p("(2 + 3) * 4");
    EXPECT_EQ(p.getPostfix(), "2 3 + 4 *");
}

TEST(TPostfixTest, unary_minus_rpn) {
    TPostfix p("-5 + (-2)");
    EXPECT_EQ(p.getPostfix(), "5 u- 2 u- +");
}

TEST(TPostfixTest, var_named_neg) {
    TPostfix p("neg");
    std::vector<std::pair<std::string, double>> v;
    v.push_back(std::make_pair("neg", 2.0));
    EXPECT_NEAR(p.evalWithVars(v), 2.0, 1e-9);
}

TEST(TPostfixTest, sin_rpn) {
    TPostfix p("sin(0) + 1");
    EXPECT_EQ(p.getPostfix(), "0 sin 1 +");
}

TEST(TPostfixTest, vars_order) {
    TPostfix p("x + y * x + _z");
    const std::vector<std::string>& v = p.getVars();
    EXPECT_EQ(v.size(), 3u);
    EXPECT_EQ(v[0], "x");
    EXPECT_EQ(v[1], "y");
    EXPECT_EQ(v[2], "_z");
}

TEST(TPostfixTest, eval_vars) {
    TPostfix p("-sin(0) + x * (-2 + 3.5)");
    std::vector<std::pair<std::string, double>> v;
    v.push_back(std::make_pair("x", 4.0));
    EXPECT_NEAR(p.evalWithVars(v), 6.0, 1e-9);
}

TEST(TPostfixTest, missing_var) {
    TPostfix p("x + 1");
    std::vector<std::pair<std::string, double>> v;
    EXPECT_THROW(p.evalWithVars(v), std::runtime_error);
}

TEST(TPostfixTest, div_zero) {
    TPostfix p("10 / (x - x)");
    std::vector<std::pair<std::string, double>> v;
    v.push_back(std::make_pair("x", 2.0));
    EXPECT_THROW(p.evalWithVars(v), std::domain_error);
}

TEST(TPostfixTest, stream_ok) {
    TPostfix p("a * 2 + sin(b)");
    std::istringstream in("5 0");
    std::ostringstream out;
    EXPECT_NEAR(p.evalFromStream(in, out), 10.0, 1e-9);
}

TEST(TPostfixTest, stream_bad) {
    TPostfix p("a + 1");
    std::istringstream in("abc");
    std::ostringstream out;
    EXPECT_THROW(p.evalFromStream(in, out), std::runtime_error);
}

TEST(TPostfixTest, stream_trailing_chars) {
    TPostfix p("x + 1");
    std::istringstream in("2abc");
    std::ostringstream out;
    EXPECT_THROW(p.evalFromStream(in, out), std::runtime_error);
}

TEST(TPostfixTest, empty_expr) {
    EXPECT_THROW(TPostfix(""), std::invalid_argument);
}

TEST(TPostfixTest, syntax_errs) {
    EXPECT_THROW(TPostfix("1 + * 2"), std::invalid_argument);
    EXPECT_THROW(TPostfix("(1 + 2"), std::invalid_argument);
    EXPECT_THROW(TPostfix("1 + 2)"), std::invalid_argument);
    EXPECT_THROW(TPostfix("sin 1"), std::invalid_argument);
}