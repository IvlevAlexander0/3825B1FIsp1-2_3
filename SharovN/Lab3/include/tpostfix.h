#pragma once

#include <cstddef>
#include <iosfwd>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

class TExpressionError : public std::invalid_argument {
public:
    TExpressionError(std::size_t pos, const std::string& message);
    std::size_t GetPosition() const noexcept { return position; }

private:
    std::size_t position;
};

class TPostfix {
public:
    explicit TPostfix(std::string text);

    const std::string& GetExpression() const noexcept { return expression; }
    std::string GetPostfix() const;
    double Evaluate(const std::unordered_map<std::string, double>& values) const;
    double Evaluate(std::istream& input, std::ostream& output) const;

private:
    enum class Kind { Number, Variable, Operation, Negate, Cos, LeftParen };

    struct Token {
        Kind kind;
        std::size_t position;
        std::string text;
        double value = 0.0;
    };

    void Convert();
    Token ReadNumber(std::size_t& i) const;
    static int Priority(const std::string& op);

    std::string expression;
    std::vector<Token> postfix;
    std::vector<std::string> variables;
};
