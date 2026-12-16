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

TExpressionError::TExpressionError(std::size_t position, const std::string& message)
    : std::invalid_argument("позиция " + std::to_string(position) + ": " + message),
      position_(position)
{
}

TPostfix::TPostfix(std::string expression) : expression_(std::move(expression))
{
    Convert();
}

int TPostfix::Priority(Kind kind)
{
    if (kind == Kind::Add || kind == Kind::Subtract) {
        return 1;
    }
    if (kind == Kind::Multiply || kind == Kind::Divide) {
        return 2;
    }
    if (kind == Kind::Negate) {
        return 3;
    }
    return 0;
}

TPostfix::Token TPostfix::ReadNumber(std::size_t& cursor) const
{
    const std::size_t start = cursor;
    const std::size_t size = expression_.size();
    bool hasDigits = ReadDigits(expression_, cursor);
    if (cursor < size && expression_[cursor] == '.') {
        ++cursor;
        if (ReadDigits(expression_, cursor)) {
            hasDigits = true;
        }
    }
    if (!hasDigits) {
        throw TExpressionError(start + 1, "ожидалась цифра");
    }

    if (cursor < size && (expression_[cursor] == 'e' || expression_[cursor] == 'E')) {
        const std::size_t exponent = cursor;
        ++cursor;
        if (cursor < size && (expression_[cursor] == '+' || expression_[cursor] == '-')) {
            ++cursor;
        }
        if (!ReadDigits(expression_, cursor)) {
            throw TExpressionError(exponent + 1, "в показателе степени нет цифр");
        }
    }
    if (cursor < size && expression_[cursor] == '.') {
        throw TExpressionError(cursor + 1, "лишняя десятичная точка");
    }

    Token number{Kind::Number, start + 1, expression_.substr(start, cursor - start)};
    if (!ParseDouble(number.text, number.value)) {
        throw TExpressionError(number.position, "число вне диапазона double");
    }
    return number;
}

void TPostfix::Convert()
{
    TStack<Token> operators;
    std::unordered_set<std::string> seenVariables;
    bool expectOperand = true;
    const std::size_t size = expression_.size();
    std::size_t cursor = 0;
    while (cursor < size) {
        const char c = expression_[cursor];
        const std::size_t position = cursor + 1;
        if (IsSpace(c)) {
            ++cursor;
            continue;
        }

        const bool startsNumber = IsDigit(c) || c == '.';
        if (!expectOperand && (startsNumber || IsNameStart(c) || c == '(')) {
            throw TExpressionError(position, "пропущен оператор");
        }

        if (startsNumber) {
            postfix_.push_back(ReadNumber(cursor));
            expectOperand = false;
            continue;
        }

        if (IsNameStart(c)) {
            const std::size_t start = cursor;
            while (cursor < size &&
                   (IsNameStart(expression_[cursor]) || IsDigit(expression_[cursor]))) {
                ++cursor;
            }
            const std::string name = expression_.substr(start, cursor - start);
            while (cursor < size && IsSpace(expression_[cursor])) {
                ++cursor;
            }

            const bool hasParen = cursor < size && expression_[cursor] == '(';
            if (name == "cos") {
                if (!hasParen) {
                    throw TExpressionError(cursor + 1, "после cos ожидалась открывающая скобка");
                }
                operators.Push({Kind::Cos, position, name});
                continue;
            }
            if (hasParen) {
                throw TExpressionError(position, "неизвестная функция " + name);
            }
            if (seenVariables.insert(name).second) {
                variables_.push_back(name);
            }
            postfix_.push_back({Kind::Variable, position, name});
            expectOperand = false;
            continue;
        }

        if (c == '(') {
            operators.Push({Kind::LeftParen, position, "("});
            ++cursor;
            continue;
        }

        if (c == ')') {
            if (expectOperand) {
                throw TExpressionError(position, "перед закрывающей скобкой ожидался операнд");
            }
            while (!operators.Empty() && operators.Top().kind != Kind::LeftParen) {
                postfix_.push_back(std::move(operators.Top()));
                operators.Pop();
            }
            if (operators.Empty()) {
                throw TExpressionError(position, "лишняя закрывающая скобка");
            }
            operators.Pop();
            if (!operators.Empty() && operators.Top().kind == Kind::Cos) {
                postfix_.push_back(std::move(operators.Top()));
                operators.Pop();
            }
            ++cursor;
            continue;
        }

        Kind kind;
        switch (c) {
        case '+': kind = Kind::Add; break;
        case '-': kind = Kind::Subtract; break;
        case '*': kind = Kind::Multiply; break;
        case '/': kind = Kind::Divide; break;
        default: throw TExpressionError(position, "недопустимый символ");
        }

        if (expectOperand) {
            if (kind != Kind::Subtract) {
                throw TExpressionError(position, "ожидался операнд");
            }
            operators.Push({Kind::Negate, position, "neg"});
        } else {
            while (!operators.Empty() && Priority(operators.Top().kind) >= Priority(kind)) {
                postfix_.push_back(std::move(operators.Top()));
                operators.Pop();
            }
            operators.Push({kind, position, std::string(1, c)});
            expectOperand = true;
        }
        ++cursor;
    }

    if (expectOperand) {
        throw TExpressionError(size + 1, "ожидался операнд");
    }
    while (!operators.Empty()) {
        if (operators.Top().kind == Kind::LeftParen) {
            throw TExpressionError(operators.Top().position, "не закрыта открывающая скобка");
        }
        postfix_.push_back(std::move(operators.Top()));
        operators.Pop();
    }
}

std::string TPostfix::GetPostfix() const
{
    std::string result;
    for (const Token& token : postfix_) {
        if (!result.empty()) {
            result += ' ';
        }
        result += token.text;
    }
    return result;
}

double TPostfix::Evaluate(const std::unordered_map<std::string, double>& values) const
{
    TStack<double> operands;
    for (const Token& token : postfix_) {
        if (token.kind == Kind::Number) {
            operands.Push(token.value);
        } else if (token.kind == Kind::Variable) {
            const auto found = values.find(token.text);
            if (found == values.end()) {
                throw TExpressionError(token.position, "не задана переменная " + token.text);
            }
            if (!std::isfinite(found->second)) {
                throw TExpressionError(token.position, "ожидалось конечное значение переменной");
            }
            operands.Push(found->second);
        } else if (token.kind == Kind::Negate) {
            operands.Top() = -operands.Top();
        } else if (token.kind == Kind::Cos) {
            operands.Top() = std::cos(operands.Top());
        } else {
            const double right = operands.Top();
            operands.Pop();
            double& left = operands.Top();
            switch (token.kind) {
            case Kind::Add: left += right; break;
            case Kind::Subtract: left -= right; break;
            case Kind::Multiply: left *= right; break;
            case Kind::Divide:
                if (right == 0.0) {
                    throw TExpressionError(token.position, "деление на ноль");
                }
                left /= right;
                break;
            default:
                throw std::logic_error("неизвестный оператор в ОПЗ");
            }
            if (!std::isfinite(left)) {
                throw TExpressionError(token.position, "результат вне диапазона double");
            }
        }
    }
    return operands.Top();
}

double TPostfix::Evaluate(std::istream& input, std::ostream& output) const
{
    std::unordered_map<std::string, double> values;
    for (const std::string& name : variables_) {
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
