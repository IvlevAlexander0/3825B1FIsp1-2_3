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

    enum class TokenType {
        Number,
        Variable,
        Plus,       // +
        Minus,      // - (бинарный)
        UnaryMinus, // ~ (унарный -)
        Multiply,   // *
        Divide,     // /
        Cos,        // cos
        LeftParen,  // (
        RightParen  // )
    };

    struct Token {
        TokenType type;
        std::string text;
        T numValue = static_cast<T>(0);
        size_t pos = 0; // индекс начала токена в исходной строке
    };

private:
    std::string infix_;
    std::vector<Token> tokens_;
    std::vector<Token> postfix_;

    static int Precedence(TokenType type) {
        switch (type) {
        case TokenType::Plus:
        case TokenType::Minus:
            return 1;
        case TokenType::Multiply:
        case TokenType::Divide:
            return 2;
        case TokenType::UnaryMinus:
        case TokenType::Cos:
            return 3;
        default:
            return 0;
        }
    }

    static bool IsRightAssociative(TokenType type) {
        return type == TokenType::UnaryMinus || type == TokenType::Cos;
    }

    static bool IsBinaryOperator(TokenType type) {
        return type == TokenType::Plus ||
            type == TokenType::Minus ||
            type == TokenType::Multiply ||
            type == TokenType::Divide;
    }

    static T EvalCos(T x) {
        return static_cast<T>(std::cos(static_cast<long double>(x)));
    }

    std::vector<Token> TokenizeAndValidate(const std::string& expr) const {
        std::vector<Token> rawTokens;
        size_t i = 0;
        const size_t n = expr.size();

        while (i < n) {
            unsigned char ch = static_cast<unsigned char>(expr[i]);

            if (std::isspace(ch)) {
                ++i;
                continue;
            }

            if (std::isdigit(ch) || ch == '.') {
                size_t start = i;
                bool hasDot = (ch == '.');
                bool hasDigit = std::isdigit(ch);
                ++i;

                while (i < n) {
                    unsigned char c = static_cast<unsigned char>(expr[i]);
                    if (std::isdigit(c)) {
                        hasDigit = true;
                        ++i;
                    }
                    else if (c == '.') {
                        if (hasDot) {
                            throw TSyntaxError("Invalid number format (multiple dots)", i);
                        }
                        hasDot = true;
                        ++i;
                    }
                    else {
                        break;
                    }
                }

                if (!hasDigit) {
                    throw TSyntaxError("Invalid number (lone dot)", start);
                }

                std::string numStr = expr.substr(start, i - start);
                T val = static_cast<T>(0);
                try {
                    long double parsed = std::stold(numStr);
                    val = static_cast<T>(parsed);
                }
                catch (...) {
                    throw TSyntaxError("Number out of range", start);
                }

                Token tok;
                tok.type = TokenType::Number;
                tok.text = numStr;
                tok.numValue = val;
                tok.pos = start;
                rawTokens.push_back(tok);
                continue;
            }

            if (std::isalpha(ch) || ch == '_') {
                size_t start = i;
                ++i;
                while (i < n && (std::isalnum(static_cast<unsigned char>(expr[i])) || expr[i] == '_')) {
                    ++i;
                }
                std::string ident = expr.substr(start, i - start);

                if (ident == "cos") {
                    rawTokens.push_back({ TokenType::Cos, ident, static_cast<T>(0), start });
                }
                else {
                    std::string lower = ident;
                    std::transform(lower.begin(), lower.end(), lower.begin(),
                        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                    if (lower == "sin" || lower == "ln" || lower == "exp" || lower == "tan" || lower == "sqrt") {
                        throw TSyntaxError("Unsupported function (only 'cos' is allowed)", start, ident);
                    }
                    rawTokens.push_back({ TokenType::Variable, ident, static_cast<T>(0), start });
                }
                continue;
            }

            if (ch == '(') {
                rawTokens.push_back({ TokenType::LeftParen, "(", static_cast<T>(0), i });
                ++i;
            }
            else if (ch == ')') {
                rawTokens.push_back({ TokenType::RightParen, ")", static_cast<T>(0), i });
                ++i;
            }
            else if (ch == '+') {
                rawTokens.push_back({ TokenType::Plus, "+", static_cast<T>(0), i });
                ++i;
            }
            else if (ch == '-') {
                rawTokens.push_back({ TokenType::Minus, "-", static_cast<T>(0), i });
                ++i;
            }
            else if (ch == '*') {
                rawTokens.push_back({ TokenType::Multiply, "*", static_cast<T>(0), i });
                ++i;
            }
            else if (ch == '/') {
                rawTokens.push_back({ TokenType::Divide, "/", static_cast<T>(0), i });
                ++i;
            }
            else {
                throw TSyntaxError("Unexpected character", i, std::string(1, static_cast<char>(ch)));
            }
        }

        if (rawTokens.empty()) {
            throw TSyntaxError("Empty expression", expr.empty() ? 0 : expr.size() - 1);
        }

        enum class Expect { OperandOrPrefix, OperatorOrCloseParen };
        Expect expected = Expect::OperandOrPrefix;
        int parenBalance = 0;
        size_t lastOpenParenPos = 0;

        std::vector<Token> result;
        result.reserve(rawTokens.size());

        for (size_t idx = 0; idx < rawTokens.size(); ++idx) {
            Token tok = rawTokens[idx];

            if (tok.type == TokenType::Number || tok.type == TokenType::Variable) {
                if (expected != Expect::OperandOrPrefix) {
                    throw TSyntaxError("Unexpected operand", tok.pos, tok.text);
                }
                result.push_back(tok);
                expected = Expect::OperatorOrCloseParen;
            }
            else if (tok.type == TokenType::Cos) {
                if (expected != Expect::OperandOrPrefix) {
                    throw TSyntaxError("Unexpected 'cos' function", tok.pos);
                }
                if (idx + 1 >= rawTokens.size() || rawTokens[idx + 1].type != TokenType::LeftParen) {
                    size_t errPos = (idx + 1 < rawTokens.size()) ? rawTokens[idx + 1].pos : tok.pos + tok.text.size();
                    throw TSyntaxError("Expected '(' after 'cos'", errPos);
                }
                result.push_back(tok);
                expected = Expect::OperandOrPrefix;
            }
            else if (tok.type == TokenType::LeftParen) {
                if (expected != Expect::OperandOrPrefix) {
                    throw TSyntaxError("Unexpected '(' (missing operator before parenthesis)", tok.pos);
                }
                ++parenBalance;
                lastOpenParenPos = tok.pos;
                result.push_back(tok);
                expected = Expect::OperandOrPrefix;
            }
            else if (tok.type == TokenType::RightParen) {
                if (expected == Expect::OperandOrPrefix) {
                    throw TSyntaxError("Unexpected ')' (empty parentheses or missing operand)", tok.pos);
                }
                if (parenBalance <= 0) {
                    throw TSyntaxError("Unmatched closing parenthesis ')'", tok.pos);
                }
                --parenBalance;
                result.push_back(tok);
                expected = Expect::OperatorOrCloseParen;
            }
            else if (tok.type == TokenType::Minus) {
                if (expected == Expect::OperandOrPrefix) {
                    tok.type = TokenType::UnaryMinus;
                }
                result.push_back(tok);
                expected = Expect::OperandOrPrefix;
            }
            else if (tok.type == TokenType::Plus ||
                tok.type == TokenType::Multiply ||
                tok.type == TokenType::Divide) {
                if (expected == Expect::OperandOrPrefix) {
                    throw TSyntaxError("Missing operand before binary operator", tok.pos, tok.text);
                }
                result.push_back(tok);
                expected = Expect::OperandOrPrefix;
            }
        }

        if (expected == Expect::OperandOrPrefix) {
            size_t endPos = rawTokens.back().pos + rawTokens.back().text.size();
            throw TSyntaxError("Incomplete expression (missing operand at end)", endPos > 0 ? endPos - 1 : 0);
        }

        if (parenBalance > 0) {
            throw TSyntaxError("Unclosed opening parenthesis '('", lastOpenParenPos);
        }

        return result;
    }

    std::vector<Token> ConvertToPostfix(const std::vector<Token>& tokens) const {
        TStack<Token> opStack(tokens.size() + 4);
        std::vector<Token> output;
        output.reserve(tokens.size());

        for (const auto& tok : tokens) {
            if (tok.type == TokenType::Number || tok.type == TokenType::Variable) {
                output.push_back(tok);
            }
            else if (tok.type == TokenType::Cos || tok.type == TokenType::UnaryMinus || tok.type == TokenType::LeftParen) {
                opStack.Push(tok);
            }
            else if (tok.type == TokenType::RightParen) {
                while (!opStack.IsEmpty() && opStack.Top().type != TokenType::LeftParen) {
                    output.push_back(opStack.Pop());
                }
                if (opStack.IsEmpty()) {
                    throw TSyntaxError("Mismatched parentheses", tok.pos);
                }
                opStack.Pop(); // снимаем '('
                if (!opStack.IsEmpty() && opStack.Top().type == TokenType::Cos) {
                    output.push_back(opStack.Pop());
                }
            }
            else if (IsBinaryOperator(tok.type)) {
                int p1 = Precedence(tok.type);
                while (!opStack.IsEmpty() && opStack.Top().type != TokenType::LeftParen) {
                    TokenType topType = opStack.Top().type;
                    int p2 = Precedence(topType);
                    if (p2 > p1 || (p2 == p1 && !IsRightAssociative(tok.type))) {
                        output.push_back(opStack.Pop());
                    }
                    else {
                        break;
                    }
                }
                opStack.Push(tok);
            }
        }

        while (!opStack.IsEmpty()) {
            if (opStack.Top().type == TokenType::LeftParen) {
                throw TSyntaxError("Unclosed '('", opStack.Top().pos);
            }
            output.push_back(opStack.Pop());
        }

        return output;
    }

public:
    explicit TPostfix(const std::string& expr) : infix_(expr) {
        tokens_ = TokenizeAndValidate(infix_);
        postfix_ = ConvertToPostfix(tokens_);
    }

    const std::string& GetInfix() const noexcept {
        return infix_;
    }

    std::string GetPostfixString() const {
        std::ostringstream oss;
        for (size_t i = 0; i < postfix_.size(); ++i) {
            if (i > 0) {
                oss << ' ';
            }
            if (postfix_[i].type == TokenType::UnaryMinus) {
                oss << "u-";
            }
            else {
                oss << postfix_[i].text;
            }
        }
        return oss.str();
    }

    const std::vector<Token>& GetPostfixTokens() const noexcept {
        return postfix_;
    }

    std::vector<std::string> GetVariables() const {
        std::vector<std::string> vars;
        for (const auto& tok : postfix_) {
            if (tok.type == TokenType::Variable) {
                if (std::find(vars.begin(), vars.end(), tok.text) == vars.end()) {
                    vars.push_back(tok.text);
                }
            }
        }
        return vars;
    }

    T Calculate() {
        std::map<std::string, T> varValues;
        std::vector<std::string> vars = GetVariables();

        for (const auto& name : vars) {
            while (true) {
                std::cout << "Enter value for '" << name << "': ";
                T val = static_cast<T>(0);
                if (std::cin >> val) {
                    varValues[name] = val;
                    break;
                }
                std::cout << "Invalid number. Please try again.\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
        }

        return Calculate(varValues);
    }

    T Calculate(const std::map<std::string, T>& variables) const {
        TStack<T> valStack(postfix_.size() + 4);

        for (const auto& tok : postfix_) {
            if (tok.type == TokenType::Number) {
                valStack.Push(tok.numValue);
            }
            else if (tok.type == TokenType::Variable) {
                auto it = variables.find(tok.text);
                if (it == variables.end()) {
                    throw std::runtime_error("Undefined variable: " + tok.text);
                }
                valStack.Push(it->second);
            }
            else if (tok.type == TokenType::UnaryMinus) {
                T a = valStack.Pop();
                valStack.Push(-a);
            }
            else if (tok.type == TokenType::Cos) {
                T a = valStack.Pop();
                valStack.Push(EvalCos(a));
            }
            else if (IsBinaryOperator(tok.type)) {
                T b = valStack.Pop();
                T a = valStack.Pop();
                switch (tok.type) {
                case TokenType::Plus:
                    valStack.Push(a + b);
                    break;
                case TokenType::Minus:
                    valStack.Push(a - b);
                    break;
                case TokenType::Multiply:
                    valStack.Push(a * b);
                    break;
                case TokenType::Divide:
                    if (b == static_cast<T>(0)) {
                        throw std::runtime_error("Division by zero");
                    }
                    valStack.Push(a / b);
                    break;
                default:
                    break;
                }
            }
        }

        if (valStack.Size() != 1) {
            throw std::runtime_error("Invalid postfix evaluation state");
        }

        return valStack.Pop();
    }
};