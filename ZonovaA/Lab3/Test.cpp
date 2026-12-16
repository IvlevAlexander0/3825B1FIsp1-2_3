#include <gtest/gtest.h>
#include "tpostfix.h"
#include "tstack.h"

//проверка исходного выражения
TEST(TPost, OrigExpr) {
    TPostfix expr("2 + 3");

    EXPECT_EQ(expr.getExpr(), "2 + 3");
}

//проверка перевода в ОПЗ
TEST(TPost, ConToPost) {
    TPostfix expr("2 + 3 * 4");

    EXPECT_EQ(expr.getPost(), "2 3 4 * +");
}

//сложения
TEST(TPost, Add) {
    TPostfix expr("2 + 3");

    EXPECT_DOUBLE_EQ(expr.calculate({}), 5.0);
}

//вычитания
TEST(TPost, Sub) {
    TPostfix expr("8 - 3");

    EXPECT_DOUBLE_EQ(expr.calculate({}), 5.0);
}

//умножения
TEST(TPost, Mul) {
    TPostfix expr("4 * 3");

    EXPECT_DOUBLE_EQ(expr.calculate({}), 12.0);
}

//деления
TEST(TPost, Div) {
    TPostfix expr("12 / 3");

    EXPECT_DOUBLE_EQ(expr.calculate({}), 4.0);
}

//приоритета операций
TEST(TPost, OperPr) {
    TPostfix expr("2 + 3 * 4");

    EXPECT_DOUBLE_EQ(expr.calculate({}), 14.0);
}

//скобок
TEST(TPost, Bra) {
    TPostfix expr("(2 + 3) * 4");

    EXPECT_DOUBLE_EQ(expr.calculate({}), 20.0);
}

//унарного минуса
TEST(TPost, UnaryM) {
    TPostfix expr("-5 + 2");

    EXPECT_DOUBLE_EQ(expr.calculate({}), -3.0);
}

//унарного минуса перед скобками
TEST(TPost, UnaBr) {
    TPostfix expr("-(2 + 3)");

    EXPECT_DOUBLE_EQ(expr.calculate({}), -5.0);
}

//функции exp
TEST(TPost, ExpFun) {
    TPostfix expr("exp(1)");

    EXPECT_NEAR(expr.calculate({}), 2.718281828, 1e-8);
}

//exp с переменной
TEST(TPost, Expon) {
    TPostfix expr("exp(x)");

    EXPECT_NEAR(expr.calculate({ {"x", 1.0} }), 2.718281828, 1e-8);
}

//нескольких переменных
TEST(TPost, Var) {
    TPostfix expr("x + y * 2");

    EXPECT_DOUBLE_EQ(expr.calculate({ {"x", 3.0}, {"y", 4.0} }), 11.0);
}

//повторяющейся переменной
TEST(TPost, RVar) {
    TPostfix expr("x + x");

    EXPECT_EQ(expr.getVar().size(), 1);

    EXPECT_DOUBLE_EQ(expr.calculate({ {"x", 5.0} }), 10.0);
}

//деления на ноль
TEST(TPost, DByZero) {
    TPostfix expr("5 / 0");

    EXPECT_THROW(expr.calculate({}),runtime_error);
}

//отсутствующего значения переменной
TEST(TPost, MisVar) {
    TPostfix expr("x + 2");

    EXPECT_THROW(expr.calculate({}),invalid_argument);
}

//пустого выражения
TEST(TPost, EmptyExpr) {
    EXPECT_THROW(TPostfix expr(""),invalid_argument);
}

//неизвестного символа
TEST(TPost, UnSym) {
    EXPECT_THROW(TPostfix expr("2 + @"),invalid_argument);
}

//лишней закрывающей скобки
TEST(TPost, ExtB) {
    EXPECT_THROW(TPostfix expr("2 + 3)"),invalid_argument);
}

//отсутствующей закрывающей скобки
TEST(TPost, MisB) {
    EXPECT_THROW(TPostfix expr("(2 + 3"),invalid_argument);
}

//отсутствующего операнда
TEST(TPost, MisOperan) {
    EXPECT_THROW(TPostfix expr("2 + * 3"),invalid_argument);
}

//двух операторов подряд
TEST(TPost, TwoOper) {
    EXPECT_THROW(TPostfix expr("2 + * 3"),invalid_argument);
}

//отсутствующего оператора
TEST(TPost, MisOper) {
    EXPECT_THROW(TPostfix expr("2 3"),invalid_argument);
}

//exp без скобок
TEST(TPost, ExpBr) {
    EXPECT_THROW(TPostfix expr("exp 2"),invalid_argument);
}

//пустых скобок
TEST(TPost, EmptyB) {
    EXPECT_THROW(TPostfix expr("()"),invalid_argument);
}

//создания пустого стека
TEST(TSt, Empty) {
    TStack<int> stack;

    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(stack.getSize(), 0);
}

//добавления элементов
TEST(TSt, Push) {
    TStack<int> stack;

    stack.push(10);
    stack.push(20);

    EXPECT_EQ(stack.getSize(), 2);
    EXPECT_EQ(stack.top(), 20);
}

//извлечения элементов
TEST(TSt, Pop) {
    TStack<int> stack;

    stack.push(10);
    stack.push(20);

    EXPECT_EQ(stack.pop(), 20);
    EXPECT_EQ(stack.pop(), 10);
    EXPECT_TRUE(stack.isEmpty());
}

//извлечения из пустого стека
TEST(TSt, PopEmpty) {
    TStack<int> stack;

    EXPECT_THROW(stack.pop(), out_of_range);
}

//просмотра пустого стека
TEST(TSt, TopEmpty) {
    TStack<int> stack;

    EXPECT_THROW(stack.top(), out_of_range);
}

//увеличения размера массива
TEST(TSt, Resize) {
    TStack<int> stack;

    for (int i = 0; i < 100; ++i) {
        stack.push(i);
    }

    EXPECT_EQ(stack.getSize(), 100);
    EXPECT_EQ(stack.top(), 99);
}

//очистки стека
TEST(TSt, Clear) {
    TStack<int> stack;

    stack.push(1);
    stack.push(2);
    stack.clear();

    EXPECT_TRUE(stack.isEmpty());
}
