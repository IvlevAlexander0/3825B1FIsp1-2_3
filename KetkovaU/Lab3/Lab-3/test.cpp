#include "pch.h"

#include "header.h"
#include <gtest/gtest.h>


TEST(StackTest, EmptyStack)
{
    TStack<int> stack;

    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_EQ(stack.Size(), 0);
}

TEST(StackTest, PushAndPop)
{
    TStack<int> stack;

    stack.Push(10);
    stack.Push(20);
    stack.Push(30);

    EXPECT_EQ(stack.Pop(), 30);
    EXPECT_EQ(stack.Pop(), 20);
    EXPECT_EQ(stack.Pop(), 10);

    EXPECT_TRUE(stack.IsEmpty());
}

TEST(StackTest, Top)
{
    TStack<int> stack;

    stack.Push(15);

    EXPECT_EQ(stack.Top(), 15);
    EXPECT_EQ(stack.Size(), 1);
}

TEST(StackTest, Resize)
{
    TStack<int> stack;

    for (int i = 0; i < 100; i++)
        stack.Push(i);

    EXPECT_EQ(stack.Size(), 100);

    for (int i = 99; i >= 0; i--)
        EXPECT_EQ(stack.Pop(), i);
}

TEST(StackTest, CopyConstructor)
{
    TStack<int> first;

    first.Push(5);
    first.Push(10);

    TStack<int> second(first);

    EXPECT_EQ(second.Pop(), 10);
    EXPECT_EQ(second.Pop(), 5);

    EXPECT_EQ(first.Size(), 2);
}

TEST(StackTest, Assignment)
{
    TStack<int> first;
    TStack<int> second;

    first.Push(10);
    first.Push(20);

    second = first;

    EXPECT_EQ(second.Pop(), 20);
    EXPECT_EQ(second.Pop(), 10);
    EXPECT_EQ(first.Size(), 2);
}

TEST(StackTest, SelfAssignment)
{
    TStack<int> stack;

    stack.Push(10);
    stack = stack;

    EXPECT_EQ(stack.Pop(), 10);
}

TEST(StackTest, PopEmptyStack)
{
    TStack<int> stack;

    EXPECT_THROW(stack.Pop(), runtime_error);
}

TEST(StackTest, TopEmptyStack)
{
    TStack<int> stack;

    EXPECT_THROW(stack.Top(), runtime_error);
}


TEST(PostfixTest, GetExpression)
{
    TPostfix expr("2 + 3 * 4");

    EXPECT_EQ(expr.GetExpression(), "2 + 3 * 4");
}


TEST(PostfixTest, BasicPostfix)
{
    TPostfix expr("2 + 3 * 4");

    EXPECT_EQ(expr.GetPostfix(), "2 3 4 * +");
}

TEST(PostfixTest, ParenthesesPostfix)
{
    TPostfix expr("(2 + 3) * 4");

    EXPECT_EQ(expr.GetPostfix(), "2 3 + 4 *");
}

TEST(PostfixTest, NestedParentheses)
{
    TPostfix expr("((2 + 3) * (4 - 1))");

    EXPECT_EQ(expr.GetPostfix(), "2 3 + 4 1 - *");
}

TEST(PostfixTest, NegativeNumberPostfix)
{
    TPostfix expr("-5 + 3");

    EXPECT_EQ(expr.GetPostfix(), "5 ~ 3 +");
}

TEST(PostfixTest, NegativeAfterBracket)
{
    TPostfix expr("2 * (-3)");

    EXPECT_EQ(expr.GetPostfix(), "2 3 ~ *");
}

TEST(PostfixTest, SeveralUnaryMinuses)
{
    TPostfix expr("--5");

    EXPECT_EQ(expr.Calculate({}), 5);
}

TEST(PostfixTest, NegativeAfterOperator)
{
    TPostfix expr("5 * -2");

    EXPECT_EQ(expr.Calculate({}), -10);
}

TEST(PostfixTest, LnPostfix)
{
    TPostfix expr("ln(2)");

    EXPECT_EQ(expr.GetPostfix(), "2 ln");
}

TEST(PostfixTest, NestedLn)
{
    TPostfix expr("ln(ln(10))");

    EXPECT_EQ(expr.GetPostfix(), "10 ln ln");
}


TEST(PostfixTest, Addition)
{
    TPostfix expr("2 + 3");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 5);
}

TEST(PostfixTest, Subtraction)
{
    TPostfix expr("10 - 4");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 6);
}

TEST(PostfixTest, Multiplication)
{
    TPostfix expr("3 * 4");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 12);
}

TEST(PostfixTest, Division)
{
    TPostfix expr("10 / 2");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 5);
}

TEST(PostfixTest, OperationsPriority)
{
    TPostfix expr("2 + 3 * 4");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 14);
}

TEST(PostfixTest, Parentheses)
{
    TPostfix expr("(2 + 3) * 4");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 20);
}

TEST(PostfixTest, RealNumbers)
{
    TPostfix expr("2.5 * 2");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 5);
}

TEST(PostfixTest, ScientificNotation)
{
    TPostfix expr("1e2 + 5");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 105);
}

TEST(PostfixTest, NegativeAtBeginning)
{
    TPostfix expr("-5 + 3");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), -2);
}

TEST(PostfixTest, NegativeAfterOpeningBracket)
{
    TPostfix expr("2 * (-3)");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), -6);
}

TEST(PostfixTest, SeveralNegativeSigns)
{
    TPostfix expr("--5");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 5);
}


TEST(PostfixTest, LnOne)
{
    TPostfix expr("ln(1)");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 0);
}

TEST(PostfixTest, LnE)
{
    TPostfix expr("ln(2.718281828459045)");

    EXPECT_NEAR(expr.Calculate({}), 1, 0.000000001);
}

TEST(PostfixTest, LnWithVariable)
{
    TPostfix expr("ln(x)");

    map<string, double> variables;
    variables["x"] = 1;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 0);
}

TEST(PostfixTest, LnNegativeArgument)
{
    TPostfix expr("ln(-2)");

    EXPECT_THROW(expr.Calculate({}), runtime_error);
}

TEST(PostfixTest, LnZero)
{
    TPostfix expr("ln(0)");

    EXPECT_THROW(expr.Calculate({}), runtime_error);
}

TEST(PostfixTest, NestedLnCalculation)
{
    TPostfix expr("ln(ln(10))");

    EXPECT_NEAR(expr.Calculate({}), log(log(10.0)), 0.000000001);
}


TEST(PostfixTest, OneVariable)
{
    TPostfix expr("x + 5");

    map<string, double> variables;
    variables["x"] = 10;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 15);
}

TEST(PostfixTest, SeveralVariables)
{
    TPostfix expr("x * y + z");

    map<string, double> variables;

    variables["x"] = 2;
    variables["y"] = 3;
    variables["z"] = 4;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 10);
}

TEST(PostfixTest, UnknownVariable)
{
    TPostfix expr("x + 2");

    EXPECT_THROW(expr.Calculate({}), runtime_error);
}

TEST(PostfixTest, RepeatedVariable)
{
    TPostfix expr("x + x");

    map<string, double> variables;
    variables["x"] = 5;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 10);
}


TEST(PostfixTest, EmptyExpression)
{
    EXPECT_THROW(TPostfix(""), ExpressionError);
}

TEST(PostfixTest, SpacesOnly)
{
    EXPECT_THROW(TPostfix("   "), ExpressionError);
}

TEST(PostfixTest, OnlyOperator)
{
    EXPECT_THROW(TPostfix("+"), ExpressionError);
}

TEST(PostfixTest, TwoOperators)
{
    EXPECT_THROW(TPostfix("2 + * 3"), ExpressionError);
}

TEST(PostfixTest, MissingClosingBracket)
{
    EXPECT_THROW(TPostfix("(2 + 3"), ExpressionError);
}

TEST(PostfixTest, MissingOpeningBracket)
{
    EXPECT_THROW(TPostfix("2 + 3)"), ExpressionError);
}

TEST(PostfixTest, MissingOperand)
{
    EXPECT_THROW(TPostfix("2 +"), ExpressionError);
}

TEST(PostfixTest, TwoNumbers)
{
    EXPECT_THROW(TPostfix("2 3"), ExpressionError);
}

TEST(PostfixTest, IncorrectCharacter)
{
    EXPECT_THROW(TPostfix("2 + @"), ExpressionError);
}

TEST(PostfixTest, EmptyBrackets)
{
    EXPECT_THROW(TPostfix("()"), ExpressionError);
}

TEST(PostfixTest, MissingFunctionBrackets)
{
    EXPECT_THROW(TPostfix("ln 2"), ExpressionError);
}

TEST(PostfixTest, TwoFunctionsWithoutBrackets)
{
    EXPECT_THROW(TPostfix("ln ln(2)"), ExpressionError);
}

TEST(PostfixTest, MissingFunctionArgument)
{
    EXPECT_THROW(TPostfix("ln()"), ExpressionError);
}

TEST(PostfixTest, MissingOperandInsideBrackets)
{
    EXPECT_THROW(TPostfix("(2 + )"), ExpressionError);
}

TEST(PostfixTest, IncorrectDecimalNumber)
{
    EXPECT_THROW(TPostfix("."), ExpressionError);
}

TEST(PostfixTest, IncorrectExponent)
{
    EXPECT_THROW(TPostfix("2e+"), ExpressionError);
}


TEST(PostfixTest, DivisionByZero)
{
    TPostfix expr("10 / 0");

    EXPECT_THROW(expr.Calculate({}), runtime_error);
}

TEST(PostfixTest, CalculationOverflow)
{
    TPostfix expr("1e308 * 1e308");

    EXPECT_THROW(expr.Calculate({}), runtime_error);
}

TEST(PostfixTest, InvalidVariableValue)
{
    TPostfix expr("x + 2");

    map<string, double> variables;
    variables["x"] = INFINITY;

    EXPECT_THROW(expr.Calculate(variables), runtime_error);
}


TEST(PostfixTest, ErrorPosition)
{
    try
    {
        TPostfix expr("2 + * 3");
        FAIL();
    }
    catch (const ExpressionError& e)
    {
        ASSERT_EQ(e.GetPositions().size(), 1);
        EXPECT_EQ(e.GetPositions()[0], 5);
    }
}

TEST(PostfixTest, TrailingOperatorPosition)
{
    try
    {
        TPostfix expr("2 +");
        FAIL();
    }
    catch (const ExpressionError& e)
    {
        ASSERT_EQ(e.GetPositions().size(), 1);
        EXPECT_EQ(e.GetPositions()[0], 3);
    }
}
