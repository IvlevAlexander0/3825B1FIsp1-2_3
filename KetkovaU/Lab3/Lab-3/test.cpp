#include "pch.h"
#include "header.h"
#include <gtest/gtest.h>
#include <limits>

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

    EXPECT_TRUE(stack.IsEmpty());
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

    EXPECT_THROW(stack.Pop(), std::runtime_error);
}

TEST(StackTest, TopEmptyStack)
{
    TStack<int> stack;

    EXPECT_THROW(stack.Top(), std::runtime_error);
}

TEST(StackTest, Clear)
{
    TStack<int> stack;

    stack.Push(1);
    stack.Push(2);
    stack.Push(3);

    stack.Clear();

    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_EQ(stack.Size(), 0);
}

TEST(StackTest, PushAfterClear)
{
    TStack<int> stack;

    stack.Push(10);
    stack.Clear();
    stack.Push(20);

    EXPECT_EQ(stack.Top(), 20);
    EXPECT_EQ(stack.Size(), 1);
}

TEST(StackTest, MultipleResizes)
{
    TStack<int> stack;

    for (int i = 0; i < 1000; i++)
        stack.Push(i);

    EXPECT_EQ(stack.Size(), 1000);

    for (int i = 999; i >= 0; i--)
        EXPECT_EQ(stack.Pop(), i);
}

TEST(StackTest, PushTopAtCapacity)
{
    TStack<std::string> stack;
    for (int i = 0; i < 10; ++i)
        stack.Push(std::to_string(i));

    stack.Push(stack.Top());
    ASSERT_EQ(stack.Size(), 11);
    EXPECT_EQ(stack.Pop(), "9");
    for (int i = 9; i >= 0; --i)
        EXPECT_EQ(stack.Pop(), std::to_string(i));
}

TEST(StackTest, CopyAfterGrowth)
{
    TStack<int> original;
    for (int i = 0; i < 41; ++i)
        original.Push(i);

    TStack<int> copy(original);
    TStack<int> assigned;
    assigned.Push(-1);
    assigned = original;
    original.Top() = 50;
    copy.Top() = 60;
    const TStack<int>& view = assigned;
    EXPECT_EQ(view.Top(), 40);
    EXPECT_EQ(original.Top(), 50);
    EXPECT_EQ(copy.Top(), 60);
    assigned.Clear();
    EXPECT_THROW(view.Top(), std::runtime_error);
    assigned.Push(7);
    EXPECT_EQ(assigned.Pop(), 7);
}

TEST(PostfixTest, DeepExpression)
{
    std::string expression = "1";
    for (int i = 0; i < 100; ++i)
        expression = "1+(" + expression + ")";

    TPostfix expr(expression);
    EXPECT_DOUBLE_EQ(expr.Calculate({}), 101);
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

TEST(PostfixTest, NegativeAfterOperator)
{
    TPostfix expr("5 * -2");

    EXPECT_EQ(expr.Calculate({}), -10);
}

TEST(PostfixTest, UnaryMinusAfterDivision)
{
    TPostfix expr("10 / -2");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), -5);
}

TEST(PostfixTest, SeveralUnaryMinuses)
{
    TPostfix expr("--5");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 5);
}

TEST(PostfixTest, ThreeUnaryMinuses)
{
    TPostfix expr("---5");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), -5);
}

TEST(PostfixTest, FourUnaryMinuses)
{
    TPostfix expr("----5");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 5);
}

TEST(PostfixTest, UnaryMinusBeforeParentheses)
{
    TPostfix expr("-(2 + 3)");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), -5);
}

TEST(PostfixTest, UnaryMinusBeforeNestedParentheses)
{
    TPostfix expr("-((2 + 3) * 2)");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), -10);
}

TEST(PostfixTest, UnaryMinusBeforeVariable)
{
    TPostfix expr("-x");

    std::map<std::string, double> variables;
    variables["x"] = 7;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), -7);
}

TEST(PostfixTest, UnaryMinusWithMultiplication)
{
    TPostfix expr("-2 * -3");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 6);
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

TEST(PostfixTest, LnWithNegativeArgumentPostfix)
{
    TPostfix expr("ln(-2)");

    EXPECT_EQ(expr.GetPostfix(), "2 ~ ln");
}

TEST(PostfixTest, LnWithExpression)
{
    TPostfix expr("ln(2 + 3)");

    EXPECT_EQ(expr.GetPostfix(), "2 3 + ln");
}

TEST(PostfixTest, LnAfterMultiplication)
{
    TPostfix expr("2 * ln(4)");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 2 * std::log(4.0));
}

TEST(PostfixTest, MultipleFunctions)
{
    TPostfix expr("ln(2) + ln(4)");

    EXPECT_NEAR(
        expr.Calculate({}),
        std::log(2.0) + std::log(4.0),
        0.000000001);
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

TEST(PostfixTest, FractionWithoutIntegerPart)
{
    TPostfix expr(".5 + .5");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 1);
}

TEST(PostfixTest, FractionWithoutDecimalPart)
{
    TPostfix expr("5. + 2");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 7);
}

TEST(PostfixTest, VerySmallNumber)
{
    TPostfix expr("0.000001 * 1000000");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 1);
}

TEST(PostfixTest, ScientificNotation)
{
    TPostfix expr("1e2 + 5");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 105);
}

TEST(PostfixTest, ScientificNotationNegativeExponent)
{
    TPostfix expr("1e-2 * 100");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 1);
}

TEST(PostfixTest, ScientificNotationPositiveExponent)
{
    TPostfix expr("2e+2");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 200);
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

TEST(PostfixTest, NegativeResult)
{
    TPostfix expr("2 - 10");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), -8);
}

TEST(PostfixTest, ZeroResult)
{
    TPostfix expr("5 - 5");

    EXPECT_DOUBLE_EQ(expr.Calculate({}), 0);
}

TEST(PostfixTest, DivisionWithNegativeNumbers)
{
    TPostfix expr("-10 / -2");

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

    std::map<std::string, double> variables;
    variables["x"] = 1;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 0);
}

TEST(PostfixTest, LnNegativeArgument)
{
    TPostfix expr("ln(-2)");

    EXPECT_THROW(expr.Calculate({}), std::runtime_error);
}

TEST(PostfixTest, LnZero)
{
    TPostfix expr("ln(0)");

    EXPECT_THROW(expr.Calculate({}), std::runtime_error);
}

TEST(PostfixTest, NestedLnCalculation)
{
    TPostfix expr("ln(ln(10))");

    EXPECT_NEAR(
        expr.Calculate({}),
        std::log(std::log(10.0)),
        0.000000001);
}

TEST(PostfixTest, LnVerySmallPositiveNumber)
{
    TPostfix expr("ln(0.000001)");

    EXPECT_NEAR(
        expr.Calculate({}),
        std::log(0.000001),
        0.000000001);
}


TEST(PostfixTest, OneVariable)
{
    TPostfix expr("x + 5");

    std::map<std::string, double> variables;
    variables["x"] = 10;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 15);
}

TEST(PostfixTest, SeveralVariables)
{
    TPostfix expr("x * y + z");

    std::map<std::string, double> variables;

    variables["x"] = 2;
    variables["y"] = 3;
    variables["z"] = 4;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 10);
}

TEST(PostfixTest, UnknownVariable)
{
    TPostfix expr("x + 2");

    EXPECT_THROW(expr.Calculate({}), std::runtime_error);
}

TEST(PostfixTest, RepeatedVariable)
{
    TPostfix expr("x + x");

    std::map<std::string, double> variables;
    variables["x"] = 5;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 10);
}

TEST(PostfixTest, VariableWithUnderscore)
{
    TPostfix expr("my_value + 2");

    std::map<std::string, double> variables;
    variables["my_value"] = 3;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 5);
}

TEST(PostfixTest, VariableWithDigits)
{
    TPostfix expr("x1 + 2");

    std::map<std::string, double> variables;
    variables["x1"] = 3;

    EXPECT_DOUBLE_EQ(expr.Calculate(variables), 5);
}

TEST(PostfixTest, InvalidVariableValue)
{
    TPostfix expr("x + 2");

    std::map<std::string, double> variables;
    variables["x"] = std::numeric_limits<double>::infinity();

    EXPECT_THROW(expr.Calculate(variables), std::runtime_error);
}

TEST(PostfixTest, NaNVariableValue)
{
    TPostfix expr("x + 2");

    std::map<std::string, double> variables;
    variables["x"] = std::numeric_limits<double>::quiet_NaN();

    EXPECT_THROW(expr.Calculate(variables), std::runtime_error);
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

TEST(PostfixTest, TwoNumbers)
{
    EXPECT_THROW(TPostfix("2 3"), ExpressionError);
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

TEST(PostfixTest, MissingExponentDigits)
{
    EXPECT_THROW(TPostfix("1e"), ExpressionError);
}

TEST(PostfixTest, MissingOperandAfterMultiplication)
{
    EXPECT_THROW(TPostfix("2 *"), ExpressionError);
}

TEST(PostfixTest, MissingOperandAfterDivision)
{
    EXPECT_THROW(TPostfix("10 /"), ExpressionError);
}

TEST(PostfixTest, PlusWithoutLeftOperand)
{
    EXPECT_THROW(TPostfix("+5"), ExpressionError);
}

TEST(PostfixTest, MultiplicationWithoutLeftOperand)
{
    EXPECT_THROW(TPostfix("*5"), ExpressionError);
}

TEST(PostfixTest, DivisionWithoutLeftOperand)
{
    EXPECT_THROW(TPostfix("/5"), ExpressionError);
}

TEST(PostfixTest, MissingOperatorBeforeBracket)
{
    EXPECT_THROW(TPostfix("2(3 + 4)"), ExpressionError);
}

TEST(PostfixTest, MissingOperatorAfterBracket)
{
    EXPECT_THROW(TPostfix("(2 + 3)4"), ExpressionError);
}

TEST(PostfixTest, MissingOperatorBeforeFunction)
{
    EXPECT_THROW(TPostfix("2 ln(3)"), ExpressionError);
}

TEST(PostfixTest, FunctionWithoutArgument)
{
    EXPECT_THROW(TPostfix("ln"), ExpressionError);
}

TEST(PostfixTest, UnclosedFunction)
{
    EXPECT_THROW(TPostfix("ln(2"), ExpressionError);
}

TEST(PostfixTest, ExtraClosingBracket)
{
    EXPECT_THROW(TPostfix("(2 + 3))"), ExpressionError);
}

TEST(PostfixTest, MultipleOpeningBrackets)
{
    EXPECT_THROW(TPostfix("(((2 + 3)"), ExpressionError);
}


TEST(PostfixTest, DivisionByZero)
{
    TPostfix expr("10 / 0");

    EXPECT_THROW(expr.Calculate({}), std::runtime_error);
}

TEST(PostfixTest, DivisionByNegativeZero)
{
    TPostfix expr("10 / -0");

    EXPECT_THROW(expr.Calculate({}), std::runtime_error);
}

TEST(PostfixTest, CalculationOverflow)
{
    TPostfix expr("1e308 * 1e308");

    EXPECT_THROW(expr.Calculate({}), std::runtime_error);
}

TEST(PostfixTest, NumberOverflow)
{
    TPostfix expr("1e999");

    EXPECT_THROW(expr.Calculate({}), std::runtime_error);
}

TEST(PostfixTest, CalculationOverflowAfterAddition)
{
    TPostfix expr("1e308 + 1e308");

    EXPECT_THROW(expr.Calculate({}), std::runtime_error);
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

TEST(PostfixTest, IncorrectCharacterPosition)
{
    try
    {
        TPostfix expr("2 + @");
        FAIL();
    }
    catch (const ExpressionError& e)
    {
        ASSERT_EQ(e.GetPositions().size(), 1);
        EXPECT_EQ(e.GetPositions()[0], 5);
    }
}

TEST(PostfixTest, MissingFunctionBracketPosition)
{
    try
    {
        TPostfix expr("ln 2");
        FAIL();
    }
    catch (const ExpressionError& e)
    {
        ASSERT_EQ(e.GetPositions().size(), 1);
        EXPECT_EQ(e.GetPositions()[0], 1);
    }
}
