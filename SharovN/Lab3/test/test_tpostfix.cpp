#include "tpostfix.h"

#include <gtest/gtest.h>
#include <cmath>
#include <limits>
#include <sstream>

namespace {

const std::unordered_map<std::string, double> noValues;

void ExpectSyntaxError(const std::string& expression, std::size_t position,
                       const std::string& message)
{
    SCOPED_TRACE(expression);
    try {
        const TPostfix calculator(expression);
        FAIL() << "ожидалась ошибка в выражении";
    } catch (const TExpressionError& error) {
        EXPECT_EQ(error.GetPosition(), position);
        EXPECT_NE(std::string(error.what()).find(message), std::string::npos);
    }
}

}

TEST(Postfix, KeepsSourceAndAppliesPrecedenceAndLeftAssociativity)
{
    const TPostfix expression(" 8 / 4 / 2 + 3 * (2 + 1) - 4 - 1 ");
    EXPECT_EQ(expression.GetExpression(), " 8 / 4 / 2 + 3 * (2 + 1) - 4 - 1 ");
    EXPECT_EQ(expression.GetPostfix(), "8 4 / 2 / 3 2 1 + * + 4 - 1 -");
    EXPECT_DOUBLE_EQ(expression.Evaluate(noValues), 5.0);
}

TEST(Postfix, HandlesUnaryMinusInOperandPositions)
{
    const TPostfix expression("-2*(-3) + 8/-2 - --1");
    EXPECT_EQ(expression.GetPostfix(), "2 neg 3 neg * 8 2 neg / + 1 neg neg -");
    EXPECT_DOUBLE_EQ(expression.Evaluate(noValues), 1.0);
    EXPECT_DOUBLE_EQ(TPostfix("-(1+2)").Evaluate(noValues), -3.0);
}

TEST(Postfix, HandlesNestedCosAndUsesRadians)
{
    const TPostfix expression("cos(cos (0)) + -cos(-x)");
    EXPECT_EQ(expression.GetPostfix(), "0 cos cos x neg cos neg +");
    EXPECT_NEAR(expression.Evaluate({{"x", 2.0}}), std::cos(1.0) - std::cos(2.0), 1e-12);
}

TEST(Postfix, ReadsDecimalAndScientificNotation)
{
    const TPostfix expression(".5 + 2. + 2E+1 - 4e-1");
    EXPECT_EQ(expression.GetPostfix(), ".5 2. + 2E+1 + 4e-1 -");
    EXPECT_NEAR(expression.Evaluate(noValues), 22.1, 1e-12);
}

TEST(Postfix, PromptsOnceInOrderOfFirstAppearance)
{
    const TPostfix expression("b + _a1 * b");
    std::istringstream input("2.5\n4\n");
    std::ostringstream output;
    EXPECT_DOUBLE_EQ(expression.Evaluate(input, output), 12.5);
    EXPECT_EQ(output.str(), "b = _a1 = ");
}

TEST(Postfix, DoesNotPromptForNumericExpressions)
{
    std::istringstream input;
    std::ostringstream output;
    EXPECT_DOUBLE_EQ(TPostfix("1 + cos(0)").Evaluate(input, output), 2.0);
    EXPECT_TRUE(output.str().empty());
}

TEST(Postfix, RejectsInvalidOrMissingVariableInput)
{
    const TPostfix expression("x");
    for (const char* value : {"", "\n", "2 3\n", "3xyz\n", "1e999\n"}) {
        SCOPED_TRACE(value);
        std::istringstream input(value);
        std::ostringstream output;
        EXPECT_THROW(expression.Evaluate(input, output), std::invalid_argument);
    }
    EXPECT_THROW(expression.Evaluate(noValues), TExpressionError);
    EXPECT_THROW(expression.Evaluate({{"x", std::numeric_limits<double>::infinity()}}),
                 TExpressionError);
}

TEST(Postfix, ReportsMalformedNumbersAndUnsupportedTokens)
{
    ExpectSyntaxError(".", 1, "цифра");
    ExpectSyntaxError("1.2.3", 4, "точка");
    ExpectSyntaxError("2e+", 2, "показателе");
    ExpectSyntaxError("1e999", 1, "диапазона");
    ExpectSyntaxError("2 ^ 3", 3, "символ");
    ExpectSyntaxError("sin(1)", 1, "неизвестная функция");
    ExpectSyntaxError("cos 1", 5, "скобка");
}

TEST(Postfix, ReportsMissingOperandsAndOperators)
{
    ExpectSyntaxError("", 1, "операнд");
    ExpectSyntaxError("  ", 3, "операнд");
    ExpectSyntaxError("1 +", 4, "операнд");
    ExpectSyntaxError("1 + * 2", 5, "операнд");
    ExpectSyntaxError("1 2", 3, "оператор");
    ExpectSyntaxError("2(x)", 2, "оператор");
    ExpectSyntaxError("cos()", 5, "операнд");
}

TEST(Postfix, ReportsUnbalancedParentheses)
{
    ExpectSyntaxError("1 + (2", 5, "не закрыта");
    ExpectSyntaxError("1 + 2)", 6, "лишняя");
    ExpectSyntaxError("cos((0)", 4, "не закрыта");
}

TEST(Postfix, ReportsDivisionByZeroAtOperatorPosition)
{
    const TPostfix expression("1 / (x - x)");
    try {
        expression.Evaluate({{"x", 4.0}});
        FAIL() << "ожидалось деление на ноль";
    } catch (const TExpressionError& error) {
        EXPECT_EQ(error.GetPosition(), 3u);
        EXPECT_NE(std::string(error.what()).find("деление на ноль"), std::string::npos);
    }
    EXPECT_THROW(TPostfix("1e308 * 2").Evaluate(noValues), TExpressionError);
}

TEST(Postfix, HandlesDeeplyNestedParentheses)
{
    const std::string nested = std::string(4096, '(') + "1" + std::string(4096, ')');
    const TPostfix expression(nested);
    EXPECT_EQ(expression.GetPostfix(), "1");
    EXPECT_DOUBLE_EQ(expression.Evaluate(noValues), 1.0);
}
