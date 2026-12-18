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

// TStack

TEST(TStackTest, BasicOperationsAndLifo) {
    TStack<int> s(3);
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_FALSE(s.IsFull());
    EXPECT_EQ(s.Size(), 0u);
    EXPECT_EQ(s.Capacity(), 3u);

    s.Push(5);
    s.Push(15);
    EXPECT_EQ(s.Size(), 2u);
    EXPECT_EQ(s.Top(), 15);

    EXPECT_EQ(s.Pop(), 15);
    EXPECT_EQ(s.Pop(), 5);
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStackTest, ExceptionsOnInvalidOperations) {
    EXPECT_THROW(TStack<int> badCap(0), std::invalid_argument);

    TStack<int> s(2);
    EXPECT_THROW(s.Pop(), std::underflow_error);
    EXPECT_THROW(s.Top(), std::underflow_error);

    s.Push(1);
    s.Push(2);
    EXPECT_TRUE(s.IsFull());
    EXPECT_THROW(s.Push(3), std::overflow_error);

    s.Clear();
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_FALSE(s.IsFull());
}

TEST(TStackTest, CopyAndAssignment) {
    TStack<int> a(4);
    a.Push(100);
    a.Push(200);

    TStack<int> b(a);
    b.Push(300);
    EXPECT_EQ(a.Size(), 2u);
    EXPECT_EQ(b.Size(), 3u);
    EXPECT_EQ(b.Top(), 300);

    TStack<int> c(2);
    c = a;
    c.Pop();
    EXPECT_EQ(a.Size(), 2u);
    EXPECT_EQ(c.Size(), 1u);
    EXPECT_EQ(c.Top(), 100);
}

// TPostfix

TEST(TPostfixTest, InfixAndPostfixConversion) {
    const std::string expr = "1.5 + 2 * (x - 4) / cos(0)";
    TPostfix<> p(expr);

    EXPECT_EQ(p.GetInfix(), expr);
    EXPECT_EQ(p.GetPostfixString(), "1.5 2 x 4 - * 0 cos / +");
}

TEST(TPostfixTest, UnaryMinusAndCos) {
    TPostfix<> p("-cos(0) + (-x) * 2.5");
    EXPECT_EQ(p.GetPostfixString(), "0 cos u- x u- 2.5 * +");
    EXPECT_NEAR(p.Calculate({ {"x", 2.0} }), -6.0, kEps);

    TPostfix<> pFloat("cos(0) + 0.5 * y");
    EXPECT_NEAR(pFloat.Calculate({ {"y", 4.0f} }), 3.0f, 1e-5f);
}

TEST(TPostfixTest, ConsoleInputWithoutHelper) {
    TPostfix<> p("2 * a + cos(b)");

    std::istringstream fakeCin("3.5\n0\n");
    std::streambuf* oldCin = std::cin.rdbuf(fakeCin.rdbuf());

    const double res = p.Calculate();

    std::cin.rdbuf(oldCin);
    EXPECT_NEAR(res, 8.0, kEps);
}

TEST(TPostfixTest, DivisionByZeroAndMissingVariable) {
    TPostfix<> pDiv("5 / (x - x)");
    EXPECT_THROW(pDiv.Calculate({ {"x", 2.0} }), std::runtime_error);

    TPostfix<> pVar("x + y");
    EXPECT_THROW(pVar.Calculate({ {"x", 1.0} }), std::runtime_error);
}

TEST(TPostfixTest, SyntaxErrorsWithPositions) {
    EXPECT_THROW(TPostfix<> emptyExpr(""), TSyntaxError);
    EXPECT_THROW(TPostfix<> forbiddenFunc("sin(x)"), TSyntaxError);
    EXPECT_THROW(TPostfix<> unclosedParen("(1 + 2"), TSyntaxError);
    EXPECT_THROW(TPostfix<> trailingOp("2 + 3 *"), TSyntaxError);

    try {
        TPostfix<> badChar("2 + $ + 3");
        FAIL() << "Expected TSyntaxError";
    }
    catch (const TSyntaxError& e) {
        EXPECT_EQ(e.position, 4u);
    }

    try {
        TPostfix<> extraClose("(1+2))");
        FAIL() << "Expected TSyntaxError";
    }
    catch (const TSyntaxError& e) {
        EXPECT_EQ(e.position, 5u);
    }

    try {
        TPostfix<> badFloat("1.2.3");
        FAIL() << "Expected TSyntaxError";
    }
    catch (const TSyntaxError& e) {
        EXPECT_EQ(e.position, 3u);
    }
}