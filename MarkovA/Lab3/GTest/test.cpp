#include "pch.h"
#include "../Lab3/Calculator.h"
#include <cmath>
#include <string>
#include <sstream>

TEST(TestTStack, Create_Empty_TStack) {
    TStack<int> st;
    EXPECT_TRUE(st.IsEmpty());
    EXPECT_EQ(st.GetSize(), 0);

    EXPECT_THROW(st.Pop(), std::out_of_range);
    EXPECT_THROW(st.Top(), std::out_of_range);
}

TEST(TestTStack, Operator_Push_Pop_Top) {
    TStack<int> st;
    st.Push(10);
    EXPECT_FALSE(st.IsEmpty());
    EXPECT_EQ(st.GetSize(), 1);
    EXPECT_EQ(st.Top(), 10);

    st.Pop();
    EXPECT_TRUE(st.IsEmpty());
    EXPECT_EQ(st.GetSize(), 0);
    EXPECT_THROW(st.Pop(), std::out_of_range);

    st.Push(5);
    st.Push(10);
    st.Pop();
    EXPECT_EQ(st.Top(), 5);
}

TEST(TestTStack, Operator_Comparison) {
    TStack<int> empty1, empty2;
    EXPECT_TRUE(empty1 == empty2);
    EXPECT_FALSE(empty1 != empty2);

    TStack<int> s1, s2, s3;
    s1.Push(1);
    s1.Push(2);
    s2.Push(1);
    s2.Push(2);
    s3.Push(2);
    s3.Push(1);

    EXPECT_TRUE(s1 == s1);
    EXPECT_TRUE(s1 == s2);
    EXPECT_FALSE(s1 != s2);

    EXPECT_FALSE(s1 == s3);
    EXPECT_TRUE(s1 != s3);
    EXPECT_FALSE(s1 == empty1);

    s2.Push(3);
    EXPECT_FALSE(s1 == s2);
    EXPECT_TRUE(s1 != s2);
}

TEST(TestTPostfix, Constructor_GetInfix_GetPostfix) {
    TPostfix p1("a+b*c");
    EXPECT_EQ(p1.GetInfix(), "a+b*c");
    EXPECT_EQ(p1.GetPostfix(), "a b c * +");

    TPostfix p2("42.5");
    EXPECT_EQ(p2.GetInfix(), "42.5");
    EXPECT_EQ(p2.GetPostfix(), "42.5");

    TPostfix p3("var_1");
    EXPECT_EQ(p3.GetInfix(), "var_1");
    EXPECT_EQ(p3.GetPostfix(), "var_1");
}

TEST(TestTPostfix, Operations_And_Parentheses) {
    EXPECT_EQ(TPostfix("12+3").GetPostfix(), "12 3 +");
    EXPECT_EQ(TPostfix("1+23").GetPostfix(), "1 23 +");
    EXPECT_EQ(TPostfix("a/b/c-d").ToPostfix(), "a b / c / d -");
    EXPECT_EQ(TPostfix("((a+b)*(c-d))/e").ToPostfix(), "a b + c d - * e /");
    EXPECT_EQ(TPostfix("10.5-2.5*(3+1)/2").ToPostfix(), "10.5 2.5 3 1 + * 2 / -");
}

TEST(TestTPostfix, ToPostfix_Unary_Minus_And_Ln) {
    EXPECT_EQ(TPostfix("(-b+c)-d").ToPostfix(), "b ~ c + d -");
    EXPECT_EQ(TPostfix("-(a+b)").ToPostfix(), "a b + ~");
    EXPECT_EQ(TPostfix("-ln(ln(x))").ToPostfix(), "x ln ln ~");
}

// Вспомогательная функция: проверяет выброс std::invalid_argument и наличие нужной позиции в тексте ошибки
void checkErr(const std::string& expr, const std::string& pos) {
    try {
        TPostfix p(expr);
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_NE(std::string(e.what()).find(pos), std::string::npos);
    }
}

TEST(TestTPostfix, ToPostfix_Throws_Syntax_Errors) {
    checkErr("", "pos 0");
    checkErr("2 + 3", "pos 1");
    checkErr("1.2.3", "pos 3");
    checkErr("a*(b+c", "pos 2");
    checkErr("a+b)", "pos 3");
    checkErr("()", "pos 1");
    checkErr("2(a+b)", "pos 1");
    checkErr("a+*b", "pos 2");
    checkErr("a+", "pos 2");
    checkErr("ln+1", "pos 2");
}

TEST(TestTPostfix, Calculate_With_Values_Expressions) {
    EXPECT_DOUBLE_EQ(TPostfix("10.5-2.5*(3+1)/2").Calculate({}), 5.5);
    EXPECT_DOUBLE_EQ(TPostfix("20/4/2-10-3").Calculate({}), -10.5);
    EXPECT_DOUBLE_EQ(TPostfix("-a*b+(-a)").Calculate({ {"a", 3.0}, {"b", 4.0} }), -15.0);
    EXPECT_DOUBLE_EQ(TPostfix("((a+b)*(c-d))/e").Calculate({ {"a", 1.5}, {"b", 2.5}, {"c", 7.0}, {"d", 2.0}, {"e", 4.0} }), 5.0);
}

TEST(TestTPostfix, Calculate_With_Values_Ln) {
    EXPECT_NEAR(TPostfix("2*ln(x)+1").Calculate({ {"x", std::exp(2.0)} }), 5.0, 1e-9);
    EXPECT_NEAR(TPostfix("ln(ln(x))").Calculate({ {"x", std::exp(std::exp(1.0))} }), 1.0, 1e-9);
    EXPECT_NEAR(TPostfix("-ln(-x)+(b-2.5)*2").Calculate({ {"x", -std::exp(1.0)}, {"b", 5.0} }), 4.0, 1e-9);
}

TEST(TestTPostfix, Calculate_With_Values_Errors) {
    EXPECT_THROW(TPostfix("10/(a-5)").Calculate({ {"a", 5.0} }), std::runtime_error);
    EXPECT_THROW(TPostfix("ln(x)").Calculate({ {"x", 0.0} }), std::invalid_argument);
    EXPECT_THROW(TPostfix("ln(x)").Calculate({ {"x", -3.0} }), std::invalid_argument);
    EXPECT_THROW(TPostfix("a+b").Calculate({ {"a", 1.0} }), std::invalid_argument);
}

TEST(TestTPostfix, Calculate_Console_Input) {
    EXPECT_DOUBLE_EQ(TPostfix("2+3*4").Calculate(), 14.0);

    TPostfix p("a+b*a-ln(c)");
    std::istringstream in("2.5 4 1");
    std::ostringstream out;

    EXPECT_NEAR(p.Calculate(in, out), 12.5, 1e-9);
    EXPECT_EQ(out.str(), "Enter a: Enter b: Enter c: ");

    std::istringstream badIn("abc");
    std::ostringstream errOut;
    EXPECT_THROW(p.Calculate(badIn, errOut), std::invalid_argument);

    std::istringstream shortIn("2.5 4");
    EXPECT_THROW(p.Calculate(shortIn, errOut), std::invalid_argument);
}