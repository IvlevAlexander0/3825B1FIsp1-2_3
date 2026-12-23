#include "tpostfix.h"
#include "tstack.h"

#include <cctype>
#include <cmath>
#include <istream>
#include <locale>
#include <ostream>
#include <sstream>
#include <unordered_set>
#include <utility>

namespace {

bool IsDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool ReadDigits(const std::string& text, std::size_t& pos)
{
    const std::size_t start = pos;
    while (pos < text.size() && IsDigit(text[pos])) {
        ++pos;
    }
    return pos > start;
}

bool IsNameStart(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

bool IsSpace(char c)
{
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

bool ParseDouble(const std::string& text, double& value)
{
    std::istringstream input(text);
    input.imbue(std::locale::classic());
    if (!(input >> value) || !std::isfinite(value)) {
        return false;
    }
    input >> std::ws;
    return input.eof();
}

}

TExpressionError::TExpressionError(std::size_t pos, const std::string& message)
    : std::invalid_argument("позиция " + std::to_string(pos) + ": " + message),
      position(pos)
{
}

TPostfix::TPostfix(std::string text) : expression(std::move(text))
{
    Convert();
}

int TPostfix::Priority(const std::string& op)
{
    if (op == "+" || op == "-") {
        return 1;
    }
    if (op == "*" || op == "/") {
        return 2;
    }
    if (op == "neg") {
        return 3;
    }
    return 0;
}

TPostfix::Token TPostfix::ReadNumber(std::size_t& i) const
{
    const std::size_t start = i;
    const std::size_t size = expression.size();
    bool hasDigits = ReadDigits(expression, i);
    if (i < size && expression[i] == '.') {
        ++i;
        if (ReadDigits(expression, i)) {
            hasDigits = true;
        }
    }
    if (!hasDigits) {
        throw TExpressionError(start + 1, "ожидалась цифра");
    }

    if (i < size && (expression[i] == 'e' || expression[i] == 'E')) {
        const std::size_t exponent = i;
        ++i;
        if (i < size && (expression[i] == '+' || expression[i] == '-')) {
            ++i;
        }
        if (!ReadDigits(expression, i)) {
            throw TExpressionError(exponent + 1, "в показателе степени нет цифр");
        }
    }
    if (i < size && expression[i] == '.') {
        throw TExpressionError(i + 1, "лишняя десятичная точка");
    }

    Token number{Kind::Number, start + 1, expression.substr(start, i - start)};
    if (!ParseDouble(number.text, number.value)) {
        throw TExpressionError(number.position, "число вне диапазона double");
    }
    return number;
}

void TPostfix::Convert()
{
    TStack<Token> operations;
    std::unordered_set<std::string> seenVariables;
    bool needOperand = true;
    const std::size_t size = expression.size();
    std::size_t i = 0;
    while (i < size) {
        const char c = expression[i];
        const std::size_t position = i + 1;
        if (IsSpace(c)) {
            ++i;
            continue;
        }

        const bool startsNumber = IsDigit(c) || c == '.';
        if (!needOperand && (startsNumber || IsNameStart(c) || c == '(')) {
            throw TExpressionError(position, "пропущен оператор");
        }

        if (startsNumber) {
            postfix.push_back(ReadNumber(i));
            needOperand = false;
            continue;
        }

        if (IsNameStart(c)) {
            const std::size_t start = i;
            while (i < size && (IsNameStart(expression[i]) || IsDigit(expression[i]))) {
                ++i;
            }
            const std::string name = expression.substr(start, i - start);
            while (i < size && IsSpace(expression[i])) {
                ++i;
            }

            const bool hasParen = i < size && expression[i] == '(';
            if (name == "cos") {
                if (!hasParen) {
                    throw TExpressionError(i + 1, "после cos ожидалась открывающая скобка");
                }
                operations.Push({Kind::Cos, position, name});
                continue;
            }
            if (hasParen) {
                throw TExpressionError(position, "неизвестная функция " + name);
            }
            if (seenVariables.count(name) == 0) {
                seenVariables.insert(name);
                variables.push_back(name);
            }
            postfix.push_back({Kind::Variable, position, name});
            needOperand = false;
            continue;
        }

        if (c == '(') {
            operations.Push({Kind::LeftParen, position, "("});
            ++i;
            continue;
        }

        if (c == ')') {
            if (needOperand) {
                throw TExpressionError(position, "перед закрывающей скобкой ожидался операнд");
            }
            while (!operations.Empty() && operations.Top().kind != Kind::LeftParen) {
                postfix.push_back(operations.Pop());
            }
            if (operations.Empty()) {
                throw TExpressionError(position, "лишняя закрывающая скобка");
            }
            operations.Pop();
            if (!operations.Empty() && operations.Top().kind == Kind::Cos) {
                postfix.push_back(operations.Pop());
            }
            ++i;
            continue;
        }

        const std::string op(1, c);
        const int priority = Priority(op);
        if (priority == 0) {
            throw TExpressionError(position, "недопустимый символ");
        }

        if (needOperand) {
            if (c != '-') {
                throw TExpressionError(position, "ожидался операнд");
            }
            operations.Push({Kind::Negate, position, "neg"});
        } else {
            while (!operations.Empty() && Priority(operations.Top().text) >= priority) {
                postfix.push_back(operations.Pop());
            }
            operations.Push({Kind::Operation, position, op});
            needOperand = true;
        }
        ++i;
    }

    if (needOperand) {
        throw TExpressionError(size + 1, "ожидался операнд");
    }
    while (!operations.Empty()) {
        if (operations.Top().kind == Kind::LeftParen) {
            throw TExpressionError(operations.Top().position, "не закрыта открывающая скобка");
        }
        postfix.push_back(operations.Pop());
    }
}

std::string TPostfix::GetPostfix() const
{
    std::string result;
    for (const Token& token : postfix) {
        if (!result.empty()) {
            result += ' ';
        }
        result += token.text;
    }
    return result;
}

double TPostfix::Evaluate(const std::unordered_map<std::string, double>& values) const
{
    TStack<double> numbers;
    for (const Token& token : postfix) {
        if (token.kind == Kind::Number) {
            numbers.Push(token.value);
        } else if (token.kind == Kind::Variable) {
            const auto found = values.find(token.text);
            if (found == values.end()) {
                throw TExpressionError(token.position, "не задана переменная " + token.text);
            }
            if (!std::isfinite(found->second)) {
                throw TExpressionError(token.position, "ожидалось конечное значение переменной");
            }
            numbers.Push(found->second);
        } else if (token.kind == Kind::Negate) {
            numbers.Top() = -numbers.Top();
        } else if (token.kind == Kind::Cos) {
            numbers.Top() = std::cos(numbers.Top());
        } else {
            double b = numbers.Pop();
            double a = numbers.Pop();
            double result;

            if (token.text == "+") {
                result = a + b;
            } else if (token.text == "-") {
                result = a - b;
            } else if (token.text == "*") {
                result = a * b;
            } else if (token.text == "/") {
                if (b == 0) {
                    throw TExpressionError(token.position, "деление на ноль");
                }
                result = a / b;
            } else {
                throw std::logic_error("неизвестный оператор в ОПЗ");
            }

            if (!std::isfinite(result)) {
                throw TExpressionError(token.position, "результат вне диапазона double");
            }
            numbers.Push(result);
        }
    }
    return numbers.Top();
}

double TPostfix::Evaluate(std::istream& input, std::ostream& output) const
{
    std::unordered_map<std::string, double> values;
    for (const std::string& name : variables) {
        output << name << " = " << std::flush;
        std::string line;
        double value;
        if (!std::getline(input, line) || !ParseDouble(line, value)) {
            throw std::invalid_argument("некорректное значение переменной " + name);
        }
        values.emplace(name, value);
    }
    return Evaluate(values);
}
