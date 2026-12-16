#pragma once

#include <cstddef>
#include <iosfwd>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

class TExpressionError : public std::invalid_argument {
public:
    TExpressionError(std::size_t position, const std::string& message);
    std::size_t GetPosition() const noexcept { return position_; }

private:
    std::size_t position_;
};

class TPostfix {
public:
    explicit TPostfix(std::string expression);

    const std::string& GetExpression() const noexcept { return expression_; }
    std::string GetPostfix() const;
    double Evaluate(const std::unordered_map<std::string, double>& values) const;
    double Evaluate(std::istream& input, std::ostream& output) const;

private:
    enum class Kind { Number, Variable, Add, Subtract, Multiply, Divide, Negate, Cos, LeftParen };

    struct Token {
        Kind kind;
        std::size_t position;
        std::string text;
        double value = 0.0;
    };

    void Convert();
    Token ReadNumber(std::size_t& cursor) const;
    static int Priority(Kind kind);

    std::string expression_;
    std::vector<Token> postfix_;
    std::vector<std::string> variables_;
};
