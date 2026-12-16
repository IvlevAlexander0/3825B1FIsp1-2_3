
#include "pch.h"
#include "..\LAB3\lab3.cpp"

#include <sstream>
#include <cmath>
#include <stdexcept>
#include <string>

// стек

TEST(StackTests, StoresAndReturnsTopElement)
{
    TStack<int> stack;

    stack.Push(5);
    stack.Push(10);

    EXPECT_EQ(stack.Top(), 10);
}

TEST(StackTests, RemovesElementsInReverseOrder)
{
    TStack<int> stack;

    stack.Push(5);
    stack.Push(10);
    stack.Push(15);

    EXPECT_EQ(stack.Pop(), 15);
    EXPECT_EQ(stack.Pop(), 10);
    EXPECT_EQ(stack.Pop(), 5);
}

TEST(StackTests, TracksItsSize)
{
    TStack<int> stack;

    stack.Push(1);
    stack.Push(2);

    EXPECT_EQ(stack.Size(), 2);

    stack.Pop();

    EXPECT_EQ(stack.Size(), 1);
}

TEST(StackTests, ReportsWhenEmpty)
{
    TStack<int> stack;

    EXPECT_TRUE(stack.IsEmpty());

    stack.Push(1);

    EXPECT_FALSE(stack.IsEmpty());
}

TEST(StackTests, ClearsAllElements)
{
    TStack<int> stack;

    stack.Push(1);
    stack.Push(2);
    stack.Clear();

    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_EQ(stack.Size(), 0);
}

TEST(StackTests, RejectsAccessToEmptyStack)
{
    TStack<int> stack;

    EXPECT_THROW(stack.Pop(), std::out_of_range);
    EXPECT_THROW(stack.Top(), std::out_of_range);
}

// преобразование выражений

TEST(PostfixTests, ConvertsSimpleAddition)
{
    TPostfix expr("2 + 3");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "2 3 + ");
}

TEST(PostfixTests, RespectsOperatorPriority)
{
    TPostfix expr("2 + 3 * 4");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "2 3 4 * + ");
}

TEST(PostfixTests, RespectsParentheses)
{
    TPostfix expr("(2 + 3) * 4");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "2 3 + 4 * ");
}

TEST(PostfixTests, HandlesNestedParentheses)
{
    TPostfix expr("((2 + 3) * (4 - 1))");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "2 3 + 4 1 - * ");
}

TEST(PostfixTests, HandlesUnaryMinus)
{
    TPostfix expr("-5 + 3");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "5 u- 3 + ");
}

TEST(PostfixTests, HandlesNegativeNumberAfterOperator)
{
    TPostfix expr("5 * -2");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "5 2 u- * ");
}

TEST(PostfixTests, ConvertsLogarithm)
{
    TPostfix expr("ln(5)");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "5 ln ");
}

TEST(PostfixTests, HandlesNestedLogarithms)
{
    TPostfix expr("ln(ln(5))");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "5 ln ln ");
}

TEST(PostfixTests, HandlesVariables)
{
    TPostfix expr("x + y * 2");
    expr.ToPostfix();

    EXPECT_EQ(expr.GetPostfix(), "x y 2 * + ");
}

TEST(PostfixTests, RejectsEmptyExpression)
{
    TPostfix expr("");

    EXPECT_THROW(expr.ToPostfix(), std::runtime_error);
}

TEST(PostfixTests, RejectsMissingOperator)
{
    TPostfix expr("2 3");

    EXPECT_THROW(expr.ToPostfix(), std::runtime_error);
}

TEST(PostfixTests, RejectsTwoOperatorsInARow)
{
    TPostfix expr("2 + * 3");

    EXPECT_THROW(expr.ToPostfix(), std::runtime_error);
}

TEST(PostfixTests, RejectsUnclosedParenthesis)
{
    TPostfix expr("(2 + 3");

    EXPECT_THROW(expr.ToPostfix(), std::runtime_error);
}

TEST(PostfixTests, RejectsEmptyLogarithm)
{
    TPostfix expr("ln()");

    EXPECT_THROW(expr.ToPostfix(), std::runtime_error);
}

TEST(PostfixTests, RejectsIncorrectNumber)
{
    TPostfix expr("5..2");

    EXPECT_THROW(expr.ToPostfix(), std::runtime_error);
}

// вычисление выражений

TEST(CalculateTests, AddsNumbers)
{
    TPostfix expr("2 + 3");
    expr.ToPostfix();

    EXPECT_DOUBLE_EQ(expr.Calculate(), 5.0);
}

TEST(CalculateTests, SubtractsNumbers)
{
    TPostfix expr("8 - 3");
    expr.ToPostfix();

    EXPECT_DOUBLE_EQ(expr.Calculate(), 5.0);
}

TEST(CalculateTests, MultipliesNumbers)
{
    TPostfix expr("4 * 3");
    expr.ToPostfix();

    EXPECT_DOUBLE_EQ(expr.Calculate(), 12.0);
}

TEST(CalculateTests, DividesNumbers)
{
    TPostfix expr("8 / 2");
    expr.ToPostfix();

    EXPECT_DOUBLE_EQ(expr.Calculate(), 4.0);
}

TEST(CalculateTests, RespectsOperatorPriority)
{
    TPostfix expr("2 + 3 * 4");
    expr.ToPostfix();

    EXPECT_DOUBLE_EQ(expr.Calculate(), 14.0);
}

TEST(CalculateTests, CalculatesExpressionInParentheses)
{
    TPostfix expr("(2 + 3) * 4");
    expr.ToPostfix();

    EXPECT_DOUBLE_EQ(expr.Calculate(), 20.0);
}

TEST(CalculateTests, CalculatesUnaryMinus)
{
    TPostfix expr("-5 + 3");
    expr.ToPostfix();

    EXPECT_DOUBLE_EQ(expr.Calculate(), -2.0);
}

TEST(CalculateTests, CalculatesLogarithm)
{
    TPostfix expr("ln(1)");
    expr.ToPostfix();

    EXPECT_DOUBLE_EQ(expr.Calculate(), 0.0);
}

TEST(CalculateTests, UsesVariableValue)
{
    TPostfix expr("x + 2");
    expr.ToPostfix();

    std::istringstream input("5\n");
    std::streambuf* oldInput = std::cin.rdbuf(input.rdbuf());

    double result = expr.Calculate();

    std::cin.rdbuf(oldInput);

    EXPECT_DOUBLE_EQ(result, 7.0);
}

TEST(CalculateTests, UsesVariableOnlyOnce)
{
    TPostfix expr("x + x");
    expr.ToPostfix();

    std::istringstream input("5\n");
    std::streambuf* oldInput = std::cin.rdbuf(input.rdbuf());

    double result = expr.Calculate();

    std::cin.rdbuf(oldInput);

    EXPECT_DOUBLE_EQ(result, 10.0);
}

// проверка позиций ошибок

TEST(PostfixTests, ReportsMissingOperatorPosition)
{
    TPostfix expr("2 3");

    try
    {
        expr.ToPostfix();
        FAIL() << "Expected an exception";
    }
    catch (const std::runtime_error& error)
    {
        EXPECT_NE(
            std::string(error.what()).find("position 3"),
            std::string::npos
        );
    }
}

TEST(PostfixTests, ReportsInvalidCharacterPosition)
{
    TPostfix expr("2 + @");

    try
    {
        expr.ToPostfix();
        FAIL() << "Expected an exception";
    }
    catch (const std::runtime_error& error)
    {
        EXPECT_NE(
            std::string(error.what()).find("position 5"),
            std::string::npos
        );
    }
}

TEST(PostfixTests, ReportsIncorrectNumberPosition)
{
    TPostfix expr("5..2");

    try
    {
        expr.ToPostfix();
        FAIL() << "Expected an exception";
    }
    catch (const std::runtime_error& error)
    {
        EXPECT_NE(
            std::string(error.what()).find("position 3"),
            std::string::npos
        );
    }
}
