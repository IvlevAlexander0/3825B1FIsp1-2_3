#include "pch.h"
#include "../Lab3/TStack.h"
#include "../Lab3/TPostfix.h"

//тесты на добавление

TEST(tstack, push_adds_value) {
    TStack<int> stack;

    stack.push(10);
    EXPECT_EQ(10, stack.top());

    stack.push(20);
    EXPECT_EQ(20, stack.top());
}

//тесты на доступ 
TEST(tstack, top_keeps_value) {
    TStack<int> stack;
    stack.push(10);
    stack.push(20);

    EXPECT_EQ(20, stack.top());
    EXPECT_EQ(20, stack.top());
}

//тесты на удаление

TEST(tstack, pop_removes_last) {
    TStack<int> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);

    EXPECT_EQ(30, stack.top());
    stack.pop();
    EXPECT_EQ(20, stack.top());
    stack.pop();
    EXPECT_EQ(10, stack.top());
}

//тесты на пустой стек

TEST(tstack, empty_tracks_state) {
    TStack<int> stack;
    EXPECT_TRUE(stack.empty());

    stack.push(10);
    EXPECT_FALSE(stack.empty());

    stack.pop();
    EXPECT_TRUE(stack.empty());
}

TEST(tstack, empty_stack_throws) {
    TStack<int> stack;

    EXPECT_THROW(stack.top(), std::underflow_error);
    EXPECT_THROW(stack.pop(), std::underflow_error);
    EXPECT_TRUE(stack.empty());
}

//тесты на перевод

TEST(tpostfix, keeps_formula) {
    TPostfix calculator(" 12 - 3 + 4 ");

    EXPECT_EQ(" 12 - 3 + 4 ", calculator.get_formula());
    EXPECT_EQ("12 3 - 4 +", calculator.get_postfix());
}

TEST(tpostfix, single_number) {
    TPostfix calculator("12");

    EXPECT_EQ("12", calculator.get_postfix());
}

TEST(tpostfix, without_spaces) {
    TPostfix calculator("12-3-4");

    EXPECT_EQ("12 3 - 4 -", calculator.get_postfix());
}

//тесты на ошибки

TEST(tpostfix, empty_formula_throws) {
    EXPECT_THROW(TPostfix(""), std::invalid_argument);
    EXPECT_THROW(TPostfix("   "), std::invalid_argument);
}

TEST(tpostfix, missing_number_throws) {
    EXPECT_THROW(TPostfix("12 +"), std::invalid_argument);
    EXPECT_THROW(TPostfix("12 + + 3"), std::invalid_argument);
}

TEST(tpostfix, invalid_operator_throws) {
    EXPECT_THROW(TPostfix("12 3"), std::invalid_argument);
    EXPECT_THROW(TPostfix("12 % 3"), std::invalid_argument);
}

//тесты на приоритеты

TEST(tpostfix, mul_before_add) {
    TPostfix calculator("2 + 3 * 4");

    EXPECT_EQ("2 3 4 * +", calculator.get_postfix());
}

TEST(tpostfix, div_before_sub) {
    TPostfix calculator("10 - 8 / 2");

    EXPECT_EQ("10 8 2 / -", calculator.get_postfix());
}

TEST(tpostfix, equal_priority_order) {
    TPostfix calculator("8 / 4 * 2");

    EXPECT_EQ("8 4 / 2 *", calculator.get_postfix());
}

//тесты на ошибки

TEST(tpostfix, missing_right_operand) {
    EXPECT_THROW(TPostfix("4 *"), std::invalid_argument);
    EXPECT_THROW(TPostfix("8 / / 2"), std::invalid_argument);
}

//тесты на рост и копирование стека

TEST(tstack, grows_preserving_order) {
    TStack<int> stack;

    for (int i = 0; i < 1000; i++) {
        stack.push(i);
    }

    for (int i = 999; i >= 0; i--) {
        ASSERT_FALSE(stack.empty());
        EXPECT_EQ(i, stack.top());
        stack.pop();
    }

    EXPECT_TRUE(stack.empty());
}

TEST(tstack, copy_is_independent) {
    TStack<int> stack;
    stack.push(10);
    stack.push(20);

    TStack<int> copy = stack;
    copy.pop();

    EXPECT_EQ(10, copy.top());
    EXPECT_EQ(20, stack.top());
}

//тесты на перевод и позицию ошибки

TEST(tpostfix, pops_multiple_operators) {
    TPostfix calculator("1 + 2 * 3 - 4");

    EXPECT_EQ("1 2 3 * + 4 -", calculator.get_postfix());
}

TEST(tpostfix, reports_error_position) {
    try {
        TPostfix calculator("12 + * 3");
        FAIL() << "Expected std::invalid_argument";
    }
    catch (const std::invalid_argument& error) {
        EXPECT_STREQ("Expected a number at position 6", error.what());
    }
}

//тесты на вычисление

TEST(tpostfix, calculates_with_priority) {
    TPostfix calculator("2 + 3 * 4");

    EXPECT_DOUBLE_EQ(14.0, calculator.calculate());
}

TEST(tpostfix, subtracts_in_order) {
    TPostfix calculator("8 - 3 - 2");

    EXPECT_DOUBLE_EQ(3.0, calculator.calculate());
}

TEST(tpostfix, division_is_fractional) {
    TPostfix calculator("5 / 2");

    EXPECT_DOUBLE_EQ(2.5, calculator.calculate());
}

TEST(tpostfix, zero_division_throws) {
    TPostfix calculator("8 / 0");

    EXPECT_THROW(calculator.calculate(), std::domain_error);
}

//тесты на скобки

TEST(tpostfix, brackets_first) {
    TPostfix calculator("(2 + 3) * 4");

    EXPECT_EQ("2 3 + 4 *", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(20.0, calculator.calculate());
}

TEST(tpostfix, nested_brackets) {
    TPostfix calculator("2*(3+(4-1))");

    EXPECT_EQ("2 3 4 1 - + *", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(12.0, calculator.calculate());
}  //проверяет формулу со скобками внутри скобок

TEST(tpostfix, bad_brackets_throw) {
    EXPECT_THROW(TPostfix("()"), std::invalid_argument);
    EXPECT_THROW(TPostfix("(2 + )"), std::invalid_argument);
    EXPECT_THROW(TPostfix("2(3 + 4)"), std::invalid_argument);
}

TEST(tpostfix, extra_bracket_pos) {
    try {
        TPostfix calculator("2 + 3)");
        FAIL() << "Expected std::invalid_argument";
    }
    catch (const std::invalid_argument& error) {
        EXPECT_STREQ("Unexpected ) at position 6", error.what());
    }
}

TEST(tpostfix, missing_bracket_pos) {
    try {
        TPostfix calculator("2 * (3 + 4");
        FAIL() << "Expected std::invalid_argument";
    }
    catch (const std::invalid_argument& error) {
        EXPECT_STREQ("Unclosed ( at position 5", error.what());
    }
}

//тесты на унарный минус

TEST(tpostfix, minus_at_start) {
    TPostfix calculator("-2 * 3");

    EXPECT_EQ("2 u- 3 *", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(-6.0, calculator.calculate());
}

TEST(tpostfix, minus_inside_brackets) {
    TPostfix calculator("2 * (-3)");

    EXPECT_EQ("2 3 u- *", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(-6.0, calculator.calculate());
}

TEST(tpostfix, minus_before_brackets) {
    TPostfix calculator("-(2 + 3) * 4");

    EXPECT_EQ("2 3 + u- 4 *", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(-20.0, calculator.calculate());
}

TEST(tpostfix, two_minus_signs) {
    TPostfix calculator("5--2");

    EXPECT_EQ("5 2 u- -", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(7.0, calculator.calculate());
}

TEST(tpostfix, minus_without_number) {
    EXPECT_THROW(TPostfix("-"), std::invalid_argument);
    EXPECT_THROW(TPostfix("2 + -"), std::invalid_argument);
    EXPECT_THROW(TPostfix("(-)"), std::invalid_argument);
}

//тесты на дробные числа

TEST(tpostfix, adds_fractions) {
    TPostfix calculator("1.5 + 2.25");

    EXPECT_EQ("1.5 2.25 +", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(3.75, calculator.calculate());
}

TEST(tpostfix, digits_around_dot) {
    TPostfix calculator("0.5+2.0");

    EXPECT_EQ("0.5 2.0 +", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(2.5, calculator.calculate());

    EXPECT_THROW(TPostfix(".5"), std::invalid_argument);
    EXPECT_THROW(TPostfix("2."), std::invalid_argument);
}

TEST(tpostfix, negative_fraction) {
    TPostfix calculator("-1.5 * 2");

    EXPECT_EQ("1.5 u- 2 *", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(-3.0, calculator.calculate());
}

TEST(tpostfix, dot_without_digits) {
    EXPECT_THROW(TPostfix("."), std::invalid_argument);
    EXPECT_THROW(TPostfix("1 + ."), std::invalid_argument);
}

TEST(tpostfix, extra_dot_position) {
    try {
        TPostfix calculator("1.2.3");
        FAIL() << "Expected std::invalid_argument";
    }
    catch (const std::invalid_argument& error) {
        EXPECT_STREQ("Extra dot at position 4", error.what());
    }
}

//тесты на переменные

TEST(tpostfix, calculates_with_variable) {
    TPostfix calculator("2 * x + 1");
    std::istringstream input("3\n");
    std::ostringstream output;

    EXPECT_EQ("2 x * 1 +", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(7.0, calculator.calculate(input, output));
    EXPECT_EQ("x = ", output.str());
}

TEST(tpostfix, asks_once) {
    TPostfix calculator("x + x + y");
    std::istringstream input("3\n2\n");
    std::ostringstream output;

    EXPECT_DOUBLE_EQ(8.0, calculator.calculate(input, output));
    EXPECT_EQ("x = y = ", output.str());
}  //чтобы не пришлось вписывать одно и то же 

TEST(tpostfix, bad_value_throws) {
    TPostfix calculator("x");
    std::istringstream input("3abc\n");
    std::ostringstream output;

    EXPECT_THROW(calculator.calculate(input, output), std::invalid_argument);
}

TEST(tpostfix, missing_value_throws) {
    TPostfix calculator("x + y");
    std::istringstream input("3\n");
    std::ostringstream output;

    EXPECT_THROW(calculator.calculate(input, output), std::invalid_argument);
}

TEST(tpostfix, missing_sign_throws) {
    EXPECT_THROW(TPostfix("2x"), std::invalid_argument);
    EXPECT_THROW(TPostfix("x y"), std::invalid_argument);
}

//тесты на exp (свой вариант)

TEST(tpostfix, exp_of_zero) {
    TPostfix calculator("exp(0)");

    EXPECT_EQ("0 exp", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(1.0, calculator.calculate());
}

TEST(tpostfix, exp_with_variable) {
    TPostfix calculator("exp(-x) + 2 * (3.5 - 1)");
    std::istringstream input("0\n");
    std::ostringstream output;

    EXPECT_EQ("x u- exp 2 3.5 1 - * +", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(6.0, calculator.calculate(input, output));
    EXPECT_EQ("x = ", output.str());
}

TEST(tpostfix, nested_exp) {
    TPostfix calculator("exp(exp(0) - 1)");

    EXPECT_EQ("0 exp 1 - exp", calculator.get_postfix());
    EXPECT_DOUBLE_EQ(1.0, calculator.calculate());
}

TEST(tpostfix, bad_exp_throws) {
    EXPECT_THROW(TPostfix("exp()"), std::invalid_argument);
    EXPECT_THROW(TPostfix("exp(1"), std::invalid_argument);

    try {
        TPostfix calculator("exp 1");
        FAIL() << "Expected std::invalid_argument";
    }
    catch (const std::invalid_argument& error) {
        EXPECT_STREQ("Expected ( after exp at position 5", error.what());
    }
}

TEST(tpostfix, exp_overflow_throws) {
    TPostfix calculator("exp(1000)");

    EXPECT_THROW(calculator.calculate(), std::out_of_range);
}

TEST(tpostfix, mul_overflow_throws) {
    TPostfix calculator("exp(500) * exp(500)");

    EXPECT_THROW(calculator.calculate(), std::out_of_range);
}