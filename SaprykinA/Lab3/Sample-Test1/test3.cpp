#include "pch.h"
#include "..\lab3\TStack.h"
#include "..\lab3\TPostfix.h"

#include <cmath>
#include <sstream>
#include <iostream>
#include <stdexcept>

namespace {
    constexpr double kEps = 1e-7;
}

TEST(TStackAltTest, LifoAndClear) {
    TStack<int> s(4);

    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(s.Size(), 0u);

    s.Push(10);
    s.Push(20);
    s.Push(30);

    EXPECT_EQ(s.Top(), 30);
    EXPECT_EQ(s.Pop(), 30);
    EXPECT_EQ(s.Pop(), 20);
    EXPECT_EQ(s.Size(), 1u);

    s.Clear();
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStackAltTest, CapacityAndIsFull) {
    TStack<int> s(3);

    EXPECT_EQ(s.Capacity(), 3u);
    EXPECT_FALSE(s.IsFull());

    s.Push(1);
    EXPECT_FALSE(s.IsFull());

    s.Push(2);
    EXPECT_FALSE(s.IsFull());

    s.Push(3);
    EXPECT_TRUE(s.IsFull());
    EXPECT_THROW(s.Push(4), std::overflow_error);

    s.Pop();
    EXPECT_FALSE(s.IsFull());
}

TEST(TStackAltTest, Errors) {
    EXPECT_THROW(TStack<int> bad(0), std::invalid_argument);

    TStack<int> s(1);
    EXPECT_THROW(s.Pop(), std::underflow_error);
    EXPECT_THROW(s.Top(), std::underflow_error);

    s.Push(1);
    EXPECT_THROW(s.Push(2), std::overflow_error);
}

TEST(TStackAltTest, CopyAndAssignment) {
    TStack<int> a(3);
    a.Push(1);
    a.Push(2);

    TStack<int> b(a);
    b.Push(3);

    EXPECT_EQ(a.Size(), 2u);
    EXPECT_EQ(b.Size(), 3u);
    EXPECT_EQ(b.Top(), 3);

    TStack<int> c(2);
    c = a;
    c.Pop();

    EXPECT_EQ(a.Size(), 2u);
    EXPECT_EQ(c.Size(), 1u);
    EXPECT_EQ(c.Top(), 1);
}

TEST(TPostfixAltTest, InfixToPostfix) {
    TPostfix<> p("1.5 + 2 * (x - 4) / cos(0)");

    EXPECT_EQ(p.GetInfix(), "1.5 + 2 * (x - 4) / cos(0)");
    EXPECT_EQ(p.GetPostfixString(), "1.5 2 x 4 - * 0 cos / +");
}

TEST(TPostfixAltTest, UnaryMinusAndCos) {
    TPostfix<> p("-cos(0) + (-x) * 2.5");

    EXPECT_EQ(p.GetPostfixString(), "0 cos u- x u- 2.5 * +");
    EXPECT_NEAR(p.Calculate({ { "x", 2.0 } }), -6.0, kEps);
}

TEST(TPostfixAltTest, UnaryMinusBeforeParenthesis) {
    TPostfix<> p("-(a + b)");

    EXPECT_EQ(p.GetPostfixString(), "a b + u-");
    EXPECT_NEAR(p.Calculate({ { "a", 1.0 },{ "b", 2.0 } }), -3.0, kEps);
}

TEST(TPostfixAltTest, ImplicitMultiplication) {
    TPostfix<> p("2x + 3(y + 1)");

    EXPECT_EQ(p.GetPostfixString(), "2 x * 3 y 1 + * +");
    EXPECT_NEAR(p.Calculate({ { "x", 5.0 },{ "y", 2.0 } }), 19.0, kEps);
}

TEST(TPostfixAltTest, ImplicitMultiplicationCases) {
    TPostfix<> p1("2x");
    EXPECT_EQ(p1.GetPostfixString(), "2 x *");
    EXPECT_NEAR(p1.Calculate({ { "x", 3.0 } }), 6.0, kEps);

    TPostfix<> p2("2(x + 1)");
    EXPECT_EQ(p2.GetPostfixString(), "2 x 1 + *");
    EXPECT_NEAR(p2.Calculate({ { "x", 4.0 } }), 10.0, kEps);

    TPostfix<> p3("2cos(0)");
    EXPECT_EQ(p3.GetPostfixString(), "2 0 cos *");
    EXPECT_NEAR(p3.Calculate({}), 2.0, kEps);

    TPostfix<> p4("(x + 1)(y + 2)");
    EXPECT_EQ(p4.GetPostfixString(), "x 1 + y 2 + *");
    EXPECT_NEAR(p4.Calculate({ { "x", 1.0 },{ "y", 3.0 } }), 10.0, kEps);

    TPostfix<> p5("cos(0)x");
    EXPECT_EQ(p5.GetPostfixString(), "0 cos x *");
    EXPECT_NEAR(p5.Calculate({ { "x", 5.0 } }), 5.0, kEps);
}

TEST(TPostfixAltTest, CosValue) {
    TPostfix<> p("cos(0) + 0.5 * y");
    EXPECT_NEAR(p.Calculate({ { "y", 4.0 } }), 3.0, kEps);
}

TEST(TPostfixAltTest, GetVariables) {
    TPostfix<> p("x + y * x + cos(z)");

    std::vector<std::string> vars = p.GetVariables();

    ASSERT_EQ(vars.size(), 3u);
    EXPECT_EQ(vars[0], "x");
    EXPECT_EQ(vars[1], "y");
    EXPECT_EQ(vars[2], "z");
}

TEST(TPostfixAltTest, ConsoleInput) {
    TPostfix<> p("2 * a + cos(b)");

    std::istringstream fakeCin("3.5\n0\n");
    std::streambuf* oldCin = std::cin.rdbuf(fakeCin.rdbuf());

    double result = p.Calculate();

    std::cin.rdbuf(oldCin);
    EXPECT_NEAR(result, 8.0, kEps);
}

TEST(TPostfixAltTest, RuntimeErrors) {
    TPostfix<> divZero("5 / (x - x)");
    EXPECT_THROW(divZero.Calculate({ { "x", 2.0 } }), std::runtime_error);

    TPostfix<> missingVar("x + y");
    EXPECT_THROW(missingVar.Calculate({ { "x", 1.0 } }), std::runtime_error);
}

TEST(TPostfixAltTest, SyntaxErrors) {
    EXPECT_THROW(TPostfix<> p(""), TSyntaxError);
    EXPECT_THROW(TPostfix<> p("sin(x)"), TSyntaxError);
    EXPECT_THROW(TPostfix<> p("(1 + 2"), TSyntaxError);
    EXPECT_THROW(TPostfix<> p("2 + 3 *"), TSyntaxError);
    EXPECT_THROW(TPostfix<> p("cos x"), TSyntaxError);
    EXPECT_THROW(TPostfix<> p("()"), TSyntaxError);
    EXPECT_THROW(TPostfix<> p("( )"), TSyntaxError);

    try {
        TPostfix<> p("2 + $ + 3");
        FAIL() << "Expected TSyntaxError";
    }
    catch (const TSyntaxError& e) {
        EXPECT_EQ(e.position, 4u);
    }

    try {
        TPostfix<> p("(1+2))");
        FAIL() << "Expected TSyntaxError";
    }
    catch (const TSyntaxError& e) {
        EXPECT_EQ(e.position, 5u);
    }

    try {
        TPostfix<> p("1.2.3");
        FAIL() << "Expected TSyntaxError";
    }
    catch (const TSyntaxError& e) {
        EXPECT_EQ(e.position, 3u);
    }
}