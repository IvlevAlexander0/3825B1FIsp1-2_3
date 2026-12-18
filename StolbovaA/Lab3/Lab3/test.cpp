#include "pch.h"
#include <cmath>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "tstack.h"
#include "tpostfix.h"
// tstack
TEST(TStackTest, NewStackIsEmpty) {    
    TStack<int> s;

    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(0, s.GetSize());
}

TEST(TStackTest, PushAndTop) {
    TStack<int> s;
    s.Push(10);
    s.Push(20);

    EXPECT_FALSE(s.IsEmpty());
    EXPECT_EQ(2, s.GetSize());
    EXPECT_EQ(20, s.Top());
    EXPECT_EQ(2, s.GetSize());        // Top не удаляет элемент
}

TEST(TStackTest, PopReturnsElementsInReverseOrder) {
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);

    EXPECT_EQ(3, s.Pop());
    EXPECT_EQ(2, s.Pop());
    EXPECT_EQ(1, s.Pop());
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStackTest, PopAndTopOfEmptyStackThrow) {
    TStack<int> s;

    EXPECT_THROW(s.Pop(), std::out_of_range);
    EXPECT_THROW(s.Top(), std::out_of_range);
}

TEST(TStackTest, StackGrowsWhenFull) {
    TStack<int> s;
    for (int i = 0; i < 1000; i++) {
        s.Push(i);
    }

    EXPECT_EQ(1000, s.GetSize());
    EXPECT_EQ(999, s.Pop());
    EXPECT_EQ(998, s.Top());
}

TEST(TStackTest, ClearMakesStackEmptyAndUsable) {
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Clear();

    EXPECT_TRUE(s.IsEmpty());
    s.Push(5);
    EXPECT_EQ(5, s.Top());
}

TEST(TStackTest, CopyIsEqualAndIndependent) {
    TStack<int> s;
    s.Push(1);
    TStack<int> c(s);

    EXPECT_TRUE(c == s);
    c.Push(2);
    EXPECT_TRUE(c != s);
    EXPECT_EQ(1, s.GetSize());
    EXPECT_EQ(2, c.GetSize());
}

TEST(TStackTest, Assignment) {
    TStack<std::string> s;
    s.Push("abc");
    s.Push("de");
    TStack<std::string> t;
    t.Push("x");
    t = s;

    EXPECT_TRUE(t == s);
    EXPECT_EQ("de", t.Pop());
    s = s;
    EXPECT_EQ(2, s.GetSize());
    EXPECT_EQ("de", s.Top());
}

//tpostfix
TEST(TPostfixTest, InfixIsReturnedWithoutChanges) { 
    TPostfix p("2 + 3 * a");

    EXPECT_EQ("2 + 3 * a", p.GetInfix());
    EXPECT_EQ(p.GetPostfix(), p.ToPostfix());
}

TEST(TPostfixTest, PriorityAndBrackets) {
    EXPECT_EQ("a b c * +", TPostfix("a+b*c").GetPostfix());
    EXPECT_EQ("a b - c -", TPostfix("a-b-c").GetPostfix());
    EXPECT_EQ("a b / c *", TPostfix("a/b*c").GetPostfix());
    EXPECT_EQ("a b + c *", TPostfix("(a+b)*c").GetPostfix());
    EXPECT_EQ("a b + c d - *", TPostfix("((a+b))*(c-d)").GetPostfix());
}

TEST(TPostfixTest, UnaryMinus) {
    EXPECT_EQ("a ~ b +", TPostfix("-a+b").GetPostfix());
    EXPECT_EQ("a b ~ *", TPostfix("a*(-b)").GetPostfix());
    EXPECT_EQ("a b + ~ c *", TPostfix("-(a+b)*c").GetPostfix());
}

TEST(TPostfixTest, Sin) {
    EXPECT_EQ("x sin", TPostfix("sin(x)").GetPostfix());
    EXPECT_EQ("a b + sin c *", TPostfix("sin(a+b)*c").GetPostfix());
    EXPECT_EQ("x sin sin", TPostfix("sin(sin(x))").GetPostfix());
    EXPECT_EQ("x ~ sin", TPostfix("sin(-x)").GetPostfix());
    EXPECT_EQ("x sin", TPostfix("sin (x)").GetPostfix());
}

TEST(TPostfixTest, SpacesRealNumbersAndLongNames) {
    EXPECT_EQ("a b +", TPostfix("  a   +  b ").GetPostfix());
    EXPECT_EQ("2.5 x * 0.75 +", TPostfix("2.5*x+0.75").GetPostfix());
    EXPECT_EQ("alpha_1 Beta2 +", TPostfix("alpha_1 + Beta2").GetPostfix());
}

TEST(TPostfixTest, VariablesAreListedWithoutRepeats) {
    std::vector<std::string> v = TPostfix("x*y+x-sin(z)").GetVariables();

    EXPECT_EQ(3u, v.size());
    EXPECT_EQ("x", v[0]);
    EXPECT_EQ("y", v[1]);
    EXPECT_EQ("z", v[2]);
    EXPECT_EQ(0u, TPostfix("2+3").GetVariables().size());
}

//tpostfix ошибки
TEST(TPostfixErrorTest, ConstructorChecksExpression) {
    ASSERT_NO_THROW(TPostfix p("-(a+2.5)*sin(b)/c"));
    EXPECT_THROW(TPostfix p("2 +"), std::invalid_argument);
}

TEST(TPostfixErrorTest, EmptyExpression) {
    try {
        TPostfix p("   ");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Empty expression. Position: 1", e.what());
    }
}

TEST(TPostfixErrorTest, InvalidCharacter) {
    try {
        TPostfix p("a @ b");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Invalid character. Position: 3", e.what());
    }
}

TEST(TPostfixErrorTest, InvalidNumber) {
    try {
        TPostfix p("1.2.3");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Invalid number. Position: 4", e.what());
    }
}

TEST(TPostfixErrorTest, NumberEndsWithDot) {
    try {
        TPostfix p("5.");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Invalid number. Position: 2", e.what());
    }
}

TEST(TPostfixErrorTest, MissingOperator) {
    try {
        TPostfix p("2 3");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Missing operator. Position: 3", e.what());
    }
}

TEST(TPostfixErrorTest, MissingOperatorBeforeBracket) {
    try {
        TPostfix p("(a+b)c");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Missing operator. Position: 6", e.what());
    }
}

TEST(TPostfixErrorTest, TwoOperatorsInRow) {
    try {
        TPostfix p("2 + * 3");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Missing operand. Position: 5", e.what());
    }
}

TEST(TPostfixErrorTest, ExpressionEndsWithOperator) {
    try {
        TPostfix p("2 +");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Missing operand. Position: 4", e.what());
    }
}

TEST(TPostfixErrorTest, EmptyBrackets) {
    try {
        TPostfix p("()");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Missing operand. Position: 2", e.what());
    }
}

TEST(TPostfixErrorTest, MisplacedUnaryMinus) {
    try {
        TPostfix p("2*-3");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Unary minus is allowed only at the start or after '('. Position: 3",
            e.what());
    }
}

TEST(TPostfixErrorTest, SinWithoutBrackets) {
    try {
        TPostfix p("2+sin x");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Function sin requires brackets. Position: 3", e.what());
    }
}

TEST(TPostfixErrorTest, ExtraClosingBracket) {
    try {
        TPostfix p("2+3)");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Extra closing bracket. Position: 4", e.what());
    }
}

TEST(TPostfixErrorTest, MissingClosingBracket) {
    try {
        TPostfix p("a*(b+c");
        FAIL();
    }
    catch (const std::invalid_argument& e) {
        EXPECT_STREQ("Missing closing bracket. Position: 3", e.what());
    }
}

//tpostfix вычисление
TEST(TPostfixCalcTest, FourOperationsAndPriority) {
    std::map<std::string, double> v;         // переменных нет

    EXPECT_DOUBLE_EQ(5.0, TPostfix("2+3").Calculate(v));
    EXPECT_DOUBLE_EQ(5.0, TPostfix("8-3").Calculate(v));
    EXPECT_DOUBLE_EQ(12.0, TPostfix("4*3").Calculate(v));
    EXPECT_DOUBLE_EQ(4.0, TPostfix("12/3").Calculate(v));
    EXPECT_DOUBLE_EQ(14.0, TPostfix("2+3*4").Calculate(v));
}

TEST(TPostfixCalcTest, BracketsOrderAndRealNumbers) {
    std::map<std::string, double> v;

    EXPECT_DOUBLE_EQ(20.0, TPostfix("(2+3)*4").Calculate(v));
    EXPECT_DOUBLE_EQ(5.0, TPostfix("10-3-2").Calculate(v));
    EXPECT_DOUBLE_EQ(1.0, TPostfix("8/4/2").Calculate(v));
    EXPECT_NEAR(3.75, TPostfix("1.5*2.5").Calculate(v), 1e-12);
}

TEST(TPostfixCalcTest, UnaryMinus) {
    std::map<std::string, double> v;

    EXPECT_DOUBLE_EQ(-3.0, TPostfix("-5+2").Calculate(v));
    EXPECT_DOUBLE_EQ(-5.0, TPostfix("-(2+3)").Calculate(v));
    EXPECT_DOUBLE_EQ(5.0, TPostfix("2-(-3)").Calculate(v));
    EXPECT_DOUBLE_EQ(-12.0, TPostfix("-3*4").Calculate(v));
}

TEST(TPostfixCalcTest, Sin) {
    std::map<std::string, double> v;

    EXPECT_NEAR(0.0, TPostfix("sin(0)").Calculate(v), 1e-12);
    EXPECT_NEAR(1.0, TPostfix("sin(1.5707963267948966)").Calculate(v), 1e-12);
    EXPECT_NEAR(-std::sin(1.0), TPostfix("sin(-1)").Calculate(v), 1e-12);
    EXPECT_NEAR(2.0 * std::sin(3.0) + 1.0, TPostfix("2*sin(3)+1").Calculate(v), 1e-12);
    EXPECT_NEAR(std::sin(std::sin(1.0)), TPostfix("sin(sin(1))").Calculate(v), 1e-12);
}

TEST(TPostfixCalcTest, VariablesFromMap) {
    std::map<std::string, double> v;
    v["x"] = 3.0;
    v["y"] = 4.0;
    v["unused"] = 100.0;         // лишние переменные не мешают

    EXPECT_DOUBLE_EQ(11.0, TPostfix("x+y*2").Calculate(v));
    EXPECT_DOUBLE_EQ(6.0, TPostfix("x+x").Calculate(v));
    EXPECT_DOUBLE_EQ(-3.0, TPostfix("-x").Calculate(v));
    EXPECT_NEAR(std::sin(3.0), TPostfix("sin(x)").Calculate(v), 1e-12);

    TPostfix p("x*2");            // одно выражение можно считать несколько раз
    EXPECT_DOUBLE_EQ(6.0, p.Calculate(v));
    v["x"] = 5.0;
    EXPECT_DOUBLE_EQ(10.0, p.Calculate(v));
}

TEST(TPostfixCalcTest, MissingVariableThrows) {
    std::map<std::string, double> v;
    v["x"] = 1.0;
    TPostfix p("x+y");

    EXPECT_THROW(p.Calculate(v), std::invalid_argument);
}

TEST(TPostfixCalcTest, DivisionByZeroThrows) {
    std::map<std::string, double> v;
    v["x"] = 0.0;
    TPostfix a("5/0");
    TPostfix b("1/(2-2)");
    TPostfix c("1/x");

    EXPECT_THROW(a.Calculate(v), std::runtime_error);
    EXPECT_THROW(b.Calculate(v), std::runtime_error);
    EXPECT_THROW(c.Calculate(v), std::runtime_error);
    EXPECT_DOUBLE_EQ(0.0, TPostfix("0/5").Calculate(v));
}

TEST(TPostfixConsoleTest, ValuesAreReadFromStreamAndEachVariableIsAskedOnce) {
    TPostfix p("(a+b)*a");
    std::istringstream in("3 4");
    std::ostringstream out;

    EXPECT_DOUBLE_EQ(21.0, p.Calculate(in, out));
    EXPECT_EQ("Enter a: Enter b: ", out.str());
}

TEST(TPostfixConsoleTest, NothingIsAskedWithoutVariables) {
    TPostfix p("1+2");
    std::istringstream in("");
    std::ostringstream out;

    EXPECT_DOUBLE_EQ(3.0, p.Calculate(in, out));
    EXPECT_EQ("", out.str());
}

TEST(TPostfixConsoleTest, IncorrectOrMissingInputThrows) {
    TPostfix p("x+1");
    std::ostringstream out;
    std::istringstream bad("abc");
    std::istringstream empty("");

    EXPECT_THROW(p.Calculate(bad, out), std::runtime_error);
    EXPECT_THROW(p.Calculate(empty, out), std::runtime_error);
}
