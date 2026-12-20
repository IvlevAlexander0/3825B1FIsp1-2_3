#pragma once
#include "..\lab3\TStack.h"

#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include <cctype>
#include <cmath>
#include <iostream>
#include <sstream>
#include <algorithm>

struct TSyntaxError : public std::runtime_error {
    std::string errorType;
    size_t position;

    TSyntaxError(const std::string& type, size_t pos, const std::string& details = "")
        : std::runtime_error(
            type + " at index " + std::to_string(pos) +
            (details.empty() ? "" : (": " + details))
        ),
        errorType(type),
        position(pos) {
    }
};

template <typename T = double>
class TPostfix {
public:
    using ValueType = T;

    enum class Kind {
        Number,
        Variable,
        Plus,       // +
        Minus,      // - (бинарный)
        Multiply,   // *
        Divide,     // /
        Cos,        // cos
        LeftParen,  // (
        RightParen, // )
        UnaryMinus  // ~ (унарный -)
    };

    struct Token {
        Kind kind;
        std::string text;
        T value{};
        size_t pos = 0;
    };

private:
    std::string infix_;
    std::vector<Token> postfix_;

    static const std::string& FunctionName() {
        static const std::string name = "cos";
        return name;
    }

    static T ApplyFunction(T x) {
        return static_cast<T>(std::cos(static_cast<long double>(x)));
    }

    static bool IsReservedFunction(const std::string& s) {
        return s == "sin" || s == "cos" || s == "tan" ||
            s == "ln" || s == "exp" || s == "sqrt";
    }

    std::vector<Token> Tokenize() const {
        std::vector<Token> tokens;
        size_t i = 0;
        const size_t n = infix_.size();

        while (i < n) {
            unsigned char ch = static_cast<unsigned char>(infix_[i]);

            if (std::isspace(ch)) {
                ++i;
                continue;
            }

            if (std::isdigit(ch) || ch == '.') {
                size_t start = i;
                bool hasDot = false;
                bool hasDigit = false;

                while (i < n) {
                    unsigned char c = static_cast<unsigned char>(infix_[i]);

                    if (std::isdigit(c)) {
                        hasDigit = true;
                        ++i;
                    }
                    else if (c == '.') {
                        if (hasDot) {
                            throw TSyntaxError("Invalid number: multiple dots", i);
                        }
                        hasDot = true;
                        ++i;
                    }
                    else {
                        break;
                    }
                }

                if (!hasDigit) {
                    throw TSyntaxError("Invalid number: lone dot", start);
                }

                std::string num = infix_.substr(start, i - start);
                long double parsed = 0.0L;

                try {
                    parsed = std::stold(num);
                }
                catch (...) {
                    throw TSyntaxError("Number out of range", start, num);
                }

                tokens.push_back(Token{
                    Kind::Number,
                    num,
                    static_cast<T>(parsed),
                    start
                    });
                continue;
            }

            if (std::isalpha(ch) || ch == '_') {
                size_t start = i;
                ++i;

                while (i < n) {
                    unsigned char c = static_cast<unsigned char>(infix_[i]);
                    if (std::isalnum(c) || infix_[i] == '_') {
                        ++i;
                    }
                    else {
                        break;
                    }
                }

                std::string ident = infix_.substr(start, i - start);

                if (ident == FunctionName()) {
                    tokens.push_back(Token{ Kind::Cos, ident, T{}, start });
                }
                else if (IsReservedFunction(ident)) {
                    throw TSyntaxError("Unsupported function", start, ident);
                }
                else {
                    tokens.push_back(Token{ Kind::Variable, ident, T{}, start });
                }
                continue;
            }

            if (ch == '+') {
                tokens.push_back(Token{ Kind::Plus, "+", T{}, i });
            }
            else if (ch == '-') {
                tokens.push_back(Token{ Kind::Minus, "-", T{}, i });
            }
            else if (ch == '*') {
                tokens.push_back(Token{ Kind::Multiply, "*", T{}, i });
            }
            else if (ch == '/') {
                tokens.push_back(Token{ Kind::Divide, "/", T{}, i });
            }
            else if (ch == '(') {
                tokens.push_back(Token{ Kind::LeftParen, "(", T{}, i });
            }
            else if (ch == ')') {
                tokens.push_back(Token{ Kind::RightParen, ")", T{}, i });
            }
            else {
                throw TSyntaxError(
                    "Unexpected character",
                    i,
                    std::string(1, static_cast<char>(ch))
                );
            }

            ++i;
        }

        if (tokens.empty()) {
            throw TSyntaxError("Empty expression", 0);
        }

        return tokens;
    }

    struct Parser {
        const std::vector<Token>& input;
        size_t pos = 0;
        std::vector<Token> output;

        explicit Parser(const std::vector<Token>& tokens) : input(tokens) {}

        void Parse() {
            ParseExpression();

            if (pos != input.size()) {
                throw TSyntaxError(
                    "Unexpected token",
                    input[pos].pos,
                    input[pos].text
                );
            }
        }

        void ParseExpression() {
            ParseTerm();

            while (pos < input.size() &&
                (input[pos].kind == Kind::Plus ||
                    input[pos].kind == Kind::Minus)) {
                Token op = input[pos++];
                ParseTerm();
                output.push_back(op);
            }
        }

        void ParseTerm() {
            ParseFactor();

            while (pos < input.size() &&
                (input[pos].kind == Kind::Multiply ||
                    input[pos].kind == Kind::Divide)) {
                Token op = input[pos++];
                ParseFactor();
                output.push_back(op);
            }
        }

        void ParseFactor() {
            if (pos >= input.size()) {
                size_t errPos = input.empty()
                    ? 0
                    : input.back().pos + input.back().text.size();
                throw TSyntaxError("Missing operand", errPos);
            }

            Token t = input[pos];

            if (t.kind == Kind::Minus) {
                ++pos;
                ParseFactor();
                output.push_back(Token{ Kind::UnaryMinus, "u-", T{}, t.pos });
                return;
            }

            if (t.kind == Kind::Cos) {
                ++pos;

                if (pos >= input.size() || input[pos].kind != Kind::LeftParen) {
                    size_t errPos = (pos < input.size())
                        ? input[pos].pos
                        : t.pos + t.text.size();
                    throw TSyntaxError(
                        "Expected '(' after function",
                        errPos,
                        t.text
                    );
                }

                ++pos;

                ParseExpression();

                if (pos >= input.size() || input[pos].kind != Kind::RightParen) {
                    size_t errPos = (pos < input.size())
                        ? input[pos].pos
                        : input.back().pos + input.back().text.size();
                    throw TSyntaxError("Expected ')' after function argument", errPos);
                }

                ++pos;
                output.push_back(Token{ Kind::Cos, t.text, T{}, t.pos });
                return;
            }

            if (t.kind == Kind::Number || t.kind == Kind::Variable) {
                output.push_back(t);
                ++pos;
                return;
            }

            if (t.kind == Kind::LeftParen) {
                ++pos;
                ParseExpression();

                if (pos >= input.size() || input[pos].kind != Kind::RightParen) {
                    size_t errPos = (pos < input.size())
                        ? input[pos].pos
                        : input.back().pos + input.back().text.size();
                    throw TSyntaxError("Unclosed opening parenthesis", errPos);
                }

                ++pos;
                return;
            }

            throw TSyntaxError("Expected operand", t.pos, t.text);
        }
    };

    std::vector<Token> InsertImplicitMultiply(const std::vector<Token>& tokens) const {
        auto endsOperand = [](Kind k) {
            return k == Kind::Number ||
                k == Kind::Variable ||
                k == Kind::RightParen;
            };

        auto startsOperand = [](Kind k) {
            return k == Kind::Number ||
                k == Kind::Variable ||
                k == Kind::Cos ||
                k == Kind::LeftParen;
            };

        std::vector<Token> result;
        result.reserve(tokens.size() * 2);

        for (size_t i = 0; i < tokens.size(); ++i) {
            result.push_back(tokens[i]);

            if (i + 1 < tokens.size() &&
                endsOperand(tokens[i].kind) &&
                startsOperand(tokens[i + 1].kind)) {
                result.push_back(Token{
                    Kind::Multiply,
                    "*",
                    T{},
                    tokens[i].pos
                    });
            }
        }

        return result;
    }

    std::vector<Token> BuildPostfix() const {
        std::vector<Token> tokens = Tokenize();
        tokens = InsertImplicitMultiply(tokens);
        Parser parser(tokens);
        parser.Parse();
        return parser.output;
    }

public:
    explicit TPostfix(const std::string& expr)
        : infix_(expr) {
        postfix_ = BuildPostfix();
    }

    const std::string& GetInfix() const noexcept {
        return infix_;
    }

    std::string GetPostfixString() const {
        std::ostringstream out;

        for (size_t i = 0; i < postfix_.size(); ++i) {
            if (i > 0) {
                out << ' ';
            }

            if (postfix_[i].kind == Kind::UnaryMinus) {
                out << "u-";
            }
            else {
                out << postfix_[i].text;
            }
        }

        return out.str();
    }

    const std::vector<Token>& GetPostfixTokens() const noexcept {
        return postfix_;
    }

    std::vector<std::string> GetVariables() const {
        std::vector<std::string> vars;

        for (const Token& t : postfix_) {
            if (t.kind == Kind::Variable &&
                std::find(vars.begin(), vars.end(), t.text) == vars.end()) {
                vars.push_back(t.text);
            }
        }

        return vars;
    }

    T Calculate() {
        std::map<std::string, T> values;
        std::vector<std::string> vars = GetVariables();

        for (const std::string& name : vars) {
            while (true) {
                std::cout << "Enter value for '" << name << "': ";

                T value{};
                if (std::cin >> value) {
                    values[name] = value;
                    break;
                }

                std::cout << "Invalid number. Try again.\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
        }

        return Calculate(values);
    }

    T Calculate(const std::map<std::string, T>& variables) const {
        TStack<T> stack(postfix_.size() + 4);

        for (const Token& t : postfix_) {
            if (t.kind == Kind::Number) {
                stack.Push(t.value);
            }
            else if (t.kind == Kind::Variable) {
                auto it = variables.find(t.text);

                if (it == variables.end()) {
                    throw std::runtime_error("Undefined variable: " + t.text);
                }

                stack.Push(it->second);
            }
            else if (t.kind == Kind::UnaryMinus) {
                T a = stack.Pop();
                stack.Push(-a);
            }
            else if (t.kind == Kind::Cos) {
                T a = stack.Pop();
                stack.Push(ApplyFunction(a));
            }
            else if (t.kind == Kind::Plus ||
                t.kind == Kind::Minus ||
                t.kind == Kind::Multiply ||
                t.kind == Kind::Divide) {
                T b = stack.Pop();
                T a = stack.Pop();

                switch (t.kind) {
                case Kind::Plus:
                    stack.Push(a + b);
                    break;

                case Kind::Minus:
                    stack.Push(a - b);
                    break;

                case Kind::Multiply:
                    stack.Push(a * b);
                    break;

                case Kind::Divide:
                    if (b == static_cast<T>(0)) {
                        throw std::runtime_error("Division by zero");
                    }
                    stack.Push(a / b);
                    break;

                default:
                    break;
                }
            }
        }

        if (stack.Size() != 1) {
            throw std::runtime_error("Invalid postfix expression state");
        }

        return stack.Pop();
    }
};