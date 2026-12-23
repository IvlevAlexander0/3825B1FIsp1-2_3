#include "pch.h"
#include <gtest/gtest.h>
#include <sstream>
#include <map>
#include <cmath>
#include "..\Project3\TStack.h"
#include "..\Project3\TPostfix.h"

// TStack

TEST(TStackTest, ConstructorAndEmpty) {
    TStack<int> s;
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.size(), 0);
}

TEST(TStackTest, PushAndSize) {
    TStack<int> s;
    s.push(10);
    s.push(20);
    s.push(30);
    EXPECT_FALSE(s.isEmpty());
    EXPECT_EQ(s.size(), 3);
}

TEST(TStackTest, TopReturnsLast) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.top(), 3);
}

TEST(TStackTest, PopReturnsLast) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.pop(), 3);
    EXPECT_EQ(s.pop(), 2);
    EXPECT_EQ(s.pop(), 1);
    EXPECT_TRUE(s.isEmpty());
}

TEST(TStackTest, ClearEmptiesStack) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.clear();
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.size(), 0);
}

TEST(TStackTest, WorksWithStrings) {
    TStack<std::string> s;
    s.push("a");
    s.push("b");
    EXPECT_EQ(s.top(), "b");
    EXPECT_EQ(s.pop(), "b");
    EXPECT_EQ(s.pop(), "a");
}

TEST(TStackTest, WorksWithDouble) {
    TStack<double> s;
    s.push(1.5);
    s.push(2.5);
    EXPECT_DOUBLE_EQ(s.pop(), 2.5);
    EXPECT_DOUBLE_EQ(s.pop(), 1.5);
}

TEST(TStackTest, PushOverflowDoesNothing) {
    TStack<int> s(2);
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.size(), 2);
    EXPECT_EQ(s.top(), 2);
}

// TPostfix Ч геттеры

TEST(TPostfixTest, GetInfixReturnsOriginal) {
    TPostfix tp("2 + 3");
    EXPECT_EQ(tp.getInfix(), "2 + 3");
}

TEST(TPostfixTest, GetInfixKeepsSpaces) {
    TPostfix tp("  a+b  ");
    EXPECT_EQ(tp.getInfix(), "  a+b  ");
}

TEST(TPostfixTest, GetPostfixEmptyBeforeConversion) {
    TPostfix tp("2 + 3");
    EXPECT_EQ(tp.getPostfix(), "");
}

// TPostfix Ч toPostfix (корректные)

TEST(TPostfixTest, PriorityMulOverAdd) {
    TPostfix tp("2 + 3 * 4");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 4 * +");
}

TEST(TPostfixTest, ParenthesesOverridePriority) {
    TPostfix tp("(2 + 3) * 4");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 + 4 *");
}

TEST(TPostfixTest, NestedParentheses) {
    TPostfix tp("((2 + 3) * (4 - 1))");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 + 4 1 - *");
}

TEST(TPostfixTest, UnaryMinusAtStart) {
    TPostfix tp("-5 + 3");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "5 u- 3 +");
}

TEST(TPostfixTest, UnaryMinusAfterOpenBracket) {
    TPostfix tp("(-5) * 2");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "5 u- 2 *");
}

TEST(TPostfixTest, VariableInExpression) {
    TPostfix tp("a + b");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "a b +");
}

TEST(TPostfixTest, FunctionSin) {
    TPostfix tp("sin(0)");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "0 sin");
}

TEST(TPostfixTest, FunctionWithExpressionInside) {
    TPostfix tp("sin(1 + 2)");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "1 2 + sin");
}

TEST(TPostfixTest, RealNumbersWithDot) {
    TPostfix tp("1.5 + 2.5");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "1.5 2.5 +");
}

TEST(TPostfixTest, VariableNamesWithDigits) {
    TPostfix tp("x1 + y2");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "x1 y2 +");
}

// TPostfix Ч toPostfix (ошибки)

TEST(TPostfixErrorTest, InvalidCharacter) {
    TPostfix tp("2 $ 3");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "");
}

TEST(TPostfixErrorTest, OperatorWithoutOperand) {
    TPostfix tp("+ 2");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "");
}

TEST(TPostfixErrorTest, TwoOperandsInRow) {
    TPostfix tp("2 3 +");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "");
}

TEST(TPostfixErrorTest, EmptyParentheses) {
    TPostfix tp("()");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "");
}

TEST(TPostfixErrorTest, FunctionWithoutBracket) {
    TPostfix tp("sin 2");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "");
}

TEST(TPostfixErrorTest, UnknownFunctionCos) {
    TPostfix tp("cos(0)");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "");
}

// TPostfix Ч calculate(map)

TEST(TPostfixCalcTest, SimpleAddition) {
    TPostfix tp("2 + 3");
    tp.toPostfix();
    EXPECT_DOUBLE_EQ(tp.calculate(std::map<std::string, double>()), 5.0);
}

TEST(TPostfixCalcTest, SimpleSubtraction) {
    TPostfix tp("10 - 4");
    tp.toPostfix();
    EXPECT_DOUBLE_EQ(tp.calculate({}), 6.0);
}

TEST(TPostfixCalcTest, SimpleMultiplication) {
    TPostfix tp("3 * 7");
    tp.toPostfix();
    EXPECT_DOUBLE_EQ(tp.calculate({}), 21.0);
}

TEST(TPostfixCalcTest, SimpleDivision) {
    TPostfix tp("10 / 4");
    tp.toPostfix();
    EXPECT_DOUBLE_EQ(tp.calculate({}), 2.5);
}

TEST(TPostfixCalcTest, ParenthesizedNegation) {
    TPostfix tp("-(2 + 3) * 4");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 + u- 4 *");
    EXPECT_DOUBLE_EQ(tp.calculate({}), -20.0);
}

TEST(TPostfixCalcTest, RealNumbers) {
    TPostfix tp("1.5 + 2.5");
    tp.toPostfix();
    EXPECT_DOUBLE_EQ(tp.calculate({}), 4.0);
}

TEST(TPostfixCalcTest, VariablesFromMap) {
    TPostfix tp("a + b * 2");
    tp.toPostfix();
    std::map<std::string, double> vars = { {"a", 1}, {"b", 3} };
    EXPECT_DOUBLE_EQ(tp.calculate(vars), 7.0);
}

TEST(TPostfixCalcTest, SingleVariable) {
    TPostfix tp("x");
    tp.toPostfix();
    std::map<std::string, double> vars = { {"x", 42.5} };
    EXPECT_DOUBLE_EQ(tp.calculate(vars), 42.5);
}

TEST(TPostfixCalcTest, FunctionSin) {
    TPostfix tp("sin(0)");
    tp.toPostfix();
    EXPECT_DOUBLE_EQ(tp.calculate({}), 0.0);
}

TEST(TPostfixCalcTest, SinOfVariable) {
    TPostfix tp("sin(x)");
    tp.toPostfix();
    std::map<std::string, double> vars = { {"x", 0} };
    EXPECT_NEAR(tp.calculate(vars), 0.0, 1e-9);
}

// TPostfix Ч calculate(map), ошибки

TEST(TPostfixCalcErrorTest, DivisionByZero) {
    TPostfix tp("1 / 0");
    tp.toPostfix();
    EXPECT_DOUBLE_EQ(tp.calculate({}), 0.0);
}

TEST(TPostfixCalcErrorTest, MissingVariable) {
    TPostfix tp("a + b");
    tp.toPostfix();
    std::map<std::string, double> vars = { {"a", 1} };
    EXPECT_DOUBLE_EQ(tp.calculate(vars), 0.0);
}

TEST(TPostfixCalcErrorTest, CalculateWithoutToPostfix) {
    TPostfix tp("2 + 3");
    EXPECT_DOUBLE_EQ(tp.calculate({}), 0.0);
}

// TPostfix Ч сценарии

TEST(TPostfixScenarioTest, FullPipelineWithVariables) {
    TPostfix tp("a * (b + c) - sin(d)");
    tp.toPostfix();
    EXPECT_EQ(tp.getInfix(), "a * (b + c) - sin(d)");
    EXPECT_EQ(tp.getPostfix(), "a b c + * d sin -");

    std::map<std::string, double> vars = {
        {"a", 2}, {"b", 3}, {"c", 4}, {"d", 0}
    };
    EXPECT_DOUBLE_EQ(tp.calculate(vars), 14.0);
}

TEST(TPostfixBugTest, UnaryMinusWithDivisionInMiddle) {
    TPostfix tp("2 / -3 / 4");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 u- / 4 /");
    EXPECT_NEAR(tp.calculate({}), -1.0 / 6.0, 1e-9);
}

// Ќе€вное умножение

TEST(TPostfixImplicitMulTestNEW, NumberAndParentheses) {
    TPostfix tp("2(3)");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 *");
    EXPECT_DOUBLE_EQ(tp.calculate({}), 6.0);
}

TEST(TPostfixImplicitMulTestNEW, ExpressionInParentheses) {
    TPostfix tp("2(3 + 4)");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 4 + *");
    EXPECT_DOUBLE_EQ(tp.calculate({}), 14.0);
}

TEST(TPostfixImplicitMulTestNEW, TwoParentheses) {
    TPostfix tp("(2)(3)");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 *");
    EXPECT_DOUBLE_EQ(tp.calculate({}), 6.0);
}

TEST(TPostfixImplicitMulTestNEW, NumberBeforeSin) {
    TPostfix tp("2sin(0)");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 0 sin *");
    EXPECT_DOUBLE_EQ(tp.calculate({}), 0.0);
}

TEST(TPostfixImplicitMulTestNEW, NumberBeforeVariable) {
    TPostfix tp("2x");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 x *");
    std::map<std::string, double> vars = { {"x", 5} };
    EXPECT_DOUBLE_EQ(tp.calculate(vars), 10.0);
}

TEST(TPostfixImplicitMulTestNEW, VariableBeforeParentheses) {
    TPostfix tp("x(y)");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "x y *");
    std::map<std::string, double> vars = { {"x", 2}, {"y", 3} };
    EXPECT_DOUBLE_EQ(tp.calculate(vars), 6.0);
}

// ”нарный минус Ч расширенные случаи

TEST(TPostfixUnaryMinusTestNEW, BeforeFunction) {
    TPostfix tp("-sin(0) + 1");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "0 sin u- 1 +");
    EXPECT_DOUBLE_EQ(tp.calculate({}), 1.0);
}

TEST(TPostfixUnaryMinusTestNEW, DoubleMinus) {
    TPostfix tp("--5");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "5 u- u-");
    EXPECT_DOUBLE_EQ(tp.calculate({}), 5.0);
}

TEST(TPostfixUnaryMinusTestNEW, WithDivisionInMiddle) {
    TPostfix tp("2 / -3 / 4");
    tp.toPostfix();
    EXPECT_EQ(tp.getPostfix(), "2 3 u- / 4 /");
    EXPECT_NEAR(tp.calculate({}), -1.0 / 6.0, 1e-9);
}