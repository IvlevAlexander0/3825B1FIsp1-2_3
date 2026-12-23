#include <gtest/gtest.h>
#include <stdexcept>
#include <cmath>
#include <sstream>
#include "tstack.h"
#include "tpostfix.h"


TEST(TStackTest, PushPopTop) {
    TStack<int> s;
    EXPECT_TRUE(s.IsEmpty());
    s.Push(10);
    s.Push(20);
    EXPECT_EQ(s.GetSize(), 2);
    EXPECT_EQ(s.Top(), 20);
    EXPECT_EQ(s.Pop(), 20);
    EXPECT_EQ(s.Pop(), 10);
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStackTest, InvalidCapacityThrows) {
    EXPECT_THROW(TStack<int>(0), std::invalid_argument);
    EXPECT_THROW(TStack<int>(-5), std::invalid_argument);
}

TEST(TStackTest, PopFromEmptyThrows) {
    TStack<int> s;
    EXPECT_THROW(s.Pop(), std::underflow_error);
    EXPECT_THROW(s.Top(), std::underflow_error);
}

TEST(TStackTest, AutoResize) {
    TStack<int> s(2);
    for (int i = 0; i < 20; ++i) {
        s.Push(i);
    }
    EXPECT_EQ(s.GetSize(), 20);
    EXPECT_EQ(s.Top(), 19);
    for (int i = 19; i >= 0; --i) {
        EXPECT_EQ(s.Pop(), i);
    }
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStackTest, Clear) {
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Clear();
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(s.GetSize(), 0);
    s.Push(42);
    EXPECT_EQ(s.Top(), 42);
}

TEST(TStackTest, CopyAndAssignmentDeepIndependence) {
    TStack<int> s1;
    s1.Push(1);
    s1.Push(2);

    TStack<int> s2(s1);
    EXPECT_EQ(s2.GetSize(), 2);
    EXPECT_EQ(s2.Top(), 2);

    s2.Top() = 99;
    EXPECT_EQ(s2.Top(), 99);
    EXPECT_EQ(s1.Top(), 2);
    s2.Pop();
    EXPECT_EQ(s1.GetSize(), 2);
    EXPECT_EQ(s2.GetSize(), 1);

    TStack<int> s3;
    s3.Push(5);
    s3 = s1;
    EXPECT_EQ(s3.GetSize(), 2);
    EXPECT_EQ(s3.Top(), 2);

    s3.Top() = 77;
    EXPECT_EQ(s1.Top(), 2);
    EXPECT_EQ(s3.Top(), 77);

    TStack<int>& ref = s3;
    s3 = ref;
    EXPECT_EQ(s3.GetSize(), 2);
}


TEST(TPostfixTest, InfixAndPostfixSimple) {
    TPostfix p("2+3*4");
    EXPECT_EQ(p.GetInfix(), "2+3*4");
    EXPECT_EQ(p.GetPostfix(), "2 3 4 * +");
}

TEST(TPostfixTest, ParenthesesAndUnaryMinus) {
    TPostfix p("-2*(3+4)");
    EXPECT_EQ(p.GetPostfix(), "2 u- 3 4 + *");

    TPostfix p2("(-5 + 2)");
    EXPECT_EQ(p2.GetPostfix(), "5 u- 2 +");

    TPostfix p3("10 + (-3)");
    EXPECT_EQ(p3.GetPostfix(), "10 3 u- +");
}

TEST(TPostfixTest, CosFunction) {
    TPostfix p("cos(0)");
    EXPECT_EQ(p.GetPostfix(), "0 cos");
    EXPECT_NEAR(p.Calculate(), 1.0, 1e-9);

    TPostfix p2("cos(1) + 2");
    EXPECT_EQ(p2.GetPostfix(), "1 cos 2 +");
}

TEST(TPostfixTest, EmptyAndWhitespaceExpressions) {
    TPostfix p1("");
    EXPECT_FALSE(p1.IsValid());
    EXPECT_THROW(p1.GetPostfix(), PostfixException);
    EXPECT_THROW(p1.GetVariables(), PostfixException);

    TPostfix p2("   ");
    EXPECT_FALSE(p2.IsValid());
    EXPECT_THROW(p2.GetPostfix(), PostfixException);
}

TEST(TPostfixTest, InvalidNumbers) {
    TPostfix p1("1.2.3");
    EXPECT_FALSE(p1.IsValid());
    EXPECT_THROW(p1.GetPostfix(), PostfixException);

    TPostfix p2(".");
    EXPECT_FALSE(p2.IsValid());
    EXPECT_THROW(p2.GetPostfix(), PostfixException);

    TPostfix p3(".5");
    EXPECT_FALSE(p3.IsValid());
    EXPECT_THROW(p3.GetPostfix(), PostfixException);

    TPostfix p4("5.");
    EXPECT_FALSE(p4.IsValid());
    EXPECT_THROW(p4.GetPostfix(), PostfixException);
}

TEST(TPostfixTest, ValidationErrorsWithPositions) {
    TPostfix p1("(1+2");
    EXPECT_FALSE(p1.IsValid());
    ASSERT_FALSE(p1.GetErrors().empty());
    EXPECT_EQ(p1.GetErrors()[0].position, 0);

    TPostfix p2("1+2)");
    EXPECT_FALSE(p2.IsValid());
    ASSERT_FALSE(p2.GetErrors().empty());
    EXPECT_EQ(p2.GetErrors()[0].position, 3);

    TPostfix p3("1++2");
    EXPECT_FALSE(p3.IsValid());
    EXPECT_FALSE(p3.GetErrors().empty());

    TPostfix p4("2 3");
    EXPECT_FALSE(p4.IsValid());
    EXPECT_FALSE(p4.GetErrors().empty());

    TPostfix p5("cos 5");
    EXPECT_FALSE(p5.IsValid());
    EXPECT_FALSE(p5.GetErrors().empty());

    TPostfix p6("2 + @");
    EXPECT_FALSE(p6.IsValid());
    ASSERT_FALSE(p6.GetErrors().empty());
    EXPECT_EQ(p6.GetErrors()[0].position, 4);
}

TEST(TPostfixTest, GetPostfixThrowsOnError) {
    TPostfix p("1+*2");
    EXPECT_THROW(p.GetPostfix(), PostfixException);
}

TEST(TPostfixTest, CalculateNumbers) {
    TPostfix p("2 + 3 * 4 - 6 / 2");
    EXPECT_NEAR(p.Calculate(), 11.0, 1e-9);
}

TEST(TPostfixTest, CalculateUnaryMinusAndParens) {
    TPostfix p("-2 * (3 + 4)");
    EXPECT_NEAR(p.Calculate(), -14.0, 1e-9);

    TPostfix p2("10 - (-5)");
    EXPECT_NEAR(p2.Calculate(), 15.0, 1e-9);
}

TEST(TPostfixTest, DivisionByZeroThrowsDomainError) {
    TPostfix p("1 / 0");
    EXPECT_THROW(p.Calculate(), std::domain_error);

    TPostfix p2("10 / (2 - 2)");
    EXPECT_THROW(p2.Calculate(), std::domain_error);
}

TEST(TPostfixTest, GetVariablesOrderAndThrow) {
    TPostfix p("b + a * b + c");
    std::vector<std::string> vars = p.GetVariables();
    ASSERT_EQ(vars.size(), 3u);
    EXPECT_EQ(vars[0], "b");
    EXPECT_EQ(vars[1], "a");
    EXPECT_EQ(vars[2], "c");

    TPostfix bad("1 +");
    EXPECT_THROW(bad.GetVariables(), PostfixException);
}

TEST(TPostfixTest, CalculateVariables) {
    TPostfix p("a + b * 2");
    EXPECT_EQ(p.GetPostfix(), "a b 2 * +");

    std::map<std::string, double> vals{{"a", 1.5}, {"b", 2.0}};
    EXPECT_NEAR(p.Calculate(vals), 5.5, 1e-9);

    EXPECT_THROW(p.Calculate(std::map<std::string, double>{{"a", 1.0}}), std::invalid_argument);
}

TEST(TPostfixTest, InteractiveCalculateValidAndInvalidInput) {
    TPostfix p("x + 2");
    {
        std::istringstream in("1.5\n");
        std::ostringstream out;
        EXPECT_NEAR(p.Calculate(in, out), 3.5, 1e-9);
    }
    {
        std::istringstream in("2abc\n");
        std::ostringstream out;
        EXPECT_THROW(p.Calculate(in, out), std::invalid_argument);
    }
    {
        std::istringstream in("   \n");
        std::ostringstream out;
        EXPECT_THROW(p.Calculate(in, out), std::invalid_argument);
    }
}

TEST(TPostfixTest, CalculateCosWithVariable) {
    TPostfix p("cos(x) + 1");
    std::map<std::string, double> vals{{"x", 0.0}};
    EXPECT_NEAR(p.Calculate(vals), 2.0, 1e-9);
}