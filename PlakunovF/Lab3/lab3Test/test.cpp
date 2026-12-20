#include <gtest/gtest.h>
#include <map>
#include <cmath>
#include <stdexcept>
#include "TStack.h"
#include "TPostfix.h"

// Тесты для класса TStack

TEST(TStackTest, NewStackIsEmpty)
{
    TStack<int> st(3);

    EXPECT_TRUE(st.IsEmpty());
    EXPECT_FALSE(st.IsFull());
}

TEST(TStackTest, PushAndPop)
{
    TStack<int> st(3);

    st.Push(10);
    st.Push(20);

    EXPECT_EQ(st.Top(), 20);
    EXPECT_EQ(st.Pop(), 20);
    EXPECT_EQ(st.Pop(), 10);
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TStackTest, StackCanBecomeFull)
{
    TStack<int> st(2);

    st.Push(1);
    st.Push(2);

    EXPECT_TRUE(st.IsFull());
}

TEST(TStackTest, PopFromEmptyStack)
{
    TStack<int> st(2);

    EXPECT_THROW(st.Pop(), std::invalid_argument);
}

TEST(TStackTest, PushToFullStack)
{
    TStack<int> st(1);

    st.Push(5);

    EXPECT_THROW(st.Push(10), std::invalid_argument);
}

TEST(TStackTest, CopyConstructor)
{
    TStack<int> first(3);
    first.Push(7);
    first.Push(8);

    TStack<int> second(first);

    EXPECT_EQ(second.Pop(), 8);
    EXPECT_EQ(second.Pop(), 7);
    EXPECT_TRUE(second.IsEmpty());
}

TEST(TStackTest, Assignment)
{
    TStack<int> first(2);
    first.Push(15);

    TStack<int> second(4);
    second.Push(30);
    second = first;

    EXPECT_EQ(second.Pop(), 15);
    EXPECT_TRUE(second.IsEmpty());
}


// Тесты для класса TPostfix

TEST(TPostfixTest, GetInfixExpression)
{
    TPostfix p("2+3");

    EXPECT_EQ(p.GetInfix(), "2+3");
}

TEST(TPostfixTest, ConvertSimpleExpression)
{
    TPostfix p("2+3");

    EXPECT_EQ(p.GetPostfix(), "2 3 +");
}

TEST(TPostfixTest, MultiplicationHasHigherPriority)
{
    TPostfix p("2+3*4");

    EXPECT_DOUBLE_EQ(p.Calculate({}), 14.0);
}

TEST(TPostfixTest, BracketsChangePriority)
{
    TPostfix p("(2+3)*4");

    EXPECT_DOUBLE_EQ(p.Calculate({}), 20.0);
}

TEST(TPostfixTest, CalculateWithDivision)
{
    TPostfix p("8/2-1");

    EXPECT_DOUBLE_EQ(p.Calculate({}), 3.0);
}

TEST(TPostfixTest, CalculateWithUnaryMinus)
{
    TPostfix p("-5+2");

    EXPECT_DOUBLE_EQ(p.Calculate({}), -3.0);
}

TEST(TPostfixTest, CalculateWithVariables)
{
    TPostfix p("x+y*2");
    std::map<std::string, double> values;

    values["x"] = 3;
    values["y"] = 4;

    EXPECT_DOUBLE_EQ(p.Calculate(values), 11.0);
}

TEST(TPostfixTest, GetVariableNames)
{
    TPostfix p("x+y+x");
    std::vector<std::string> names = p.GetOperands();

    ASSERT_EQ(names.size(), 2u);
    EXPECT_EQ(names[0], "x");
    EXPECT_EQ(names[1], "y");
}

TEST(TPostfixTest, CalculateExp)
{
    TPostfix p("exp(1)");

    EXPECT_NEAR(p.Calculate({}), std::exp(1.0), 0.000001);
}

TEST(TPostfixTest, DivisionByZero)
{
    TPostfix p("5/0");

    EXPECT_THROW(p.Calculate({}), std::runtime_error);
}

TEST(TPostfixTest, MissingVariableValue)
{
    TPostfix p("x+2");
    std::map<std::string, double> values;

    EXPECT_THROW(p.Calculate(values), std::invalid_argument);
}

TEST(TPostfixTest, EmptyExpression)
{
    EXPECT_THROW(TPostfix p(""), std::invalid_argument);
}

TEST(TPostfixTest, WrongExpression)
{
    EXPECT_THROW(TPostfix p("2+*3"), std::invalid_argument);
}

TEST(TPostfixTest, UnclosedBracket)
{
    EXPECT_THROW(TPostfix p("(2+3"), std::invalid_argument);
}

TEST(TPostfixTest, UnknownSymbol)
{
    EXPECT_THROW(TPostfix p("2+a$"), std::invalid_argument);
}

TEST(TStackTest, SelfAssignment)
{
    TStack<int> st(3);
    st.Push(11);
    st.Push(22);

    st = st;

    EXPECT_EQ(st.Pop(), 22);
    EXPECT_EQ(st.Pop(), 11);
    EXPECT_TRUE(st.IsEmpty());
}

TEST(TStackTest, TopOnEmptyStack)
{
    TStack<int> st(2);

    EXPECT_THROW(st.Top(), std::invalid_argument);
}

TEST(TPostfixTest, UnaryMinusAfterAddition)
{
    TPostfix p("5+-2");
    EXPECT_DOUBLE_EQ(p.Calculate({}), 3.0);
}

TEST(TPostfixTest, UnaryMinusAfterMultiplication)
{
    TPostfix p("5*-2");
    EXPECT_DOUBLE_EQ(p.Calculate({}), -10.0);
}

TEST(TPostfixTest, UnaryMinusAfterDivision)
{
    TPostfix p("8/-2");
    EXPECT_DOUBLE_EQ(p.Calculate({}), -4.0);
}

TEST(TPostfixTest, UnaryMinusAfterSubtraction)
{
    TPostfix p("5--2");
    EXPECT_DOUBLE_EQ(p.Calculate({}), 7.0);
}

TEST(TPostfixTest, MinusBeforeExp)
{
    TPostfix p("-exp(1)");
    EXPECT_NEAR(p.Calculate({}), -std::exp(1.0), 0.000001);
}
