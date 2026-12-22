#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <stdexcept>
#include <cctype>
#include <memory>
#include <limits>

template <class T>
class TStack
{
private:
    int capacity;
    int count;
    std::unique_ptr<T[]> data;

    void Resize(const T& value)
    {
        if (capacity > (std::numeric_limits<int>::max)() / 2)
            throw std::length_error("Stack capacity exceeded");

        const int newCapacity = capacity * 2;
        std::unique_ptr<T[]> newData(new T[newCapacity]);

        for (int i = 0; i < count; i++)
            newData[i] = data[i];

        newData[count] = value;
        data.swap(newData);
        capacity = newCapacity;
    }

public:
    TStack()
        : capacity(10), count(0), data(new T[capacity])
    {
    }

    TStack(const TStack& other)
        : capacity(other.capacity), count(other.count), data(new T[capacity])
    {
        for (int i = 0; i < count; i++)
            data[i] = other.data[i];
    }

    TStack& operator=(const TStack& other)
    {
        if (this != &other)
        {
            TStack copy(other);
            data.swap(copy.data);
            capacity = copy.capacity;
            count = copy.count;
        }

        return *this;
    }

    ~TStack() = default;

    void Push(const T& value)
    {
        if (count == capacity)
            Resize(value);
        else
            data[count] = value;

        ++count;
    }

    T Pop()
    {
        if (IsEmpty())
            throw std::runtime_error("Stack is empty");

        return data[--count];
    }

    T& Top()
    {
        if (IsEmpty())
            throw std::runtime_error("Stack is empty");

        return data[count - 1];
    }

    const T& Top() const
    {
        if (IsEmpty())
            throw std::runtime_error("Stack is empty");

        return data[count - 1];
    }

    bool IsEmpty() const
    {
        return count == 0;
    }

    int Size() const
    {
        return count;
    }

    void Clear()
    {
        count = 0;
    }
};


class ExpressionError : public std::runtime_error
{
private:
    std::vector<int> positions;

public:
    ExpressionError(const std::string& message, int position)
        : std::runtime_error(message)
    {
        positions.push_back(position);
    }

    const std::vector<int>& GetPositions() const
    {
        return positions;
    }
};


class TPostfix
{
private:

    struct Token
    {
        std::string value;
        int position;
        int type;

        Token()
            : value(""), position(0), type(0)
        {
        }

        Token(std::string v, int p, int t)
            : value(v), position(p), type(t)
        {
        }
    };

    // 0 - число
    // 1 - переменная
    // 2 - операция
    // 3 - открывающая скобка
    // 4 - закрывающая скобка
    // 5 - функция

    std::string expression;
    std::vector<Token> postfix;

    int Priority(const std::string& op) const
    {
        if (op == "~")
            return 3;

        if (op == "*" || op == "/")
            return 2;

        if (op == "+" || op == "-")
            return 1;

        return 0;
    }

    bool IsDigitOrDot(char c) const
    {
        return std::isdigit(static_cast<unsigned char>(c)) || c == '.';
    }

    std::vector<Token> Tokenize() const
    {
        std::vector<Token> tokens;

        int i = 0;

        while (i < static_cast<int>(expression.length()))
        {
            char c = expression[i];

            if (std::isspace(static_cast<unsigned char>(c)))
            {
                i++;
                continue;
            }

            if (IsDigitOrDot(c))
            {
                int start = i;
                int digits = 0;

                while (i < static_cast<int>(expression.length()) &&
                    std::isdigit(static_cast<unsigned char>(expression[i])))
                {
                    digits++;
                    i++;
                }

                if (i < static_cast<int>(expression.length()) &&
                    expression[i] == '.')
                {
                    i++;

                    while (i < static_cast<int>(expression.length()) &&
                        std::isdigit(static_cast<unsigned char>(expression[i])))
                    {
                        digits++;
                        i++;
                    }
                }

                if (digits == 0)
                    throw ExpressionError("Incorrect number", start + 1);

                if (i < static_cast<int>(expression.length()) &&
                    (expression[i] == 'e' || expression[i] == 'E'))
                {
                    i++;

                    if (i < static_cast<int>(expression.length()) &&
                        (expression[i] == '+' || expression[i] == '-'))
                    {
                        i++;
                    }

                    int exponentDigits = 0;

                    while (i < static_cast<int>(expression.length()) &&
                        std::isdigit(static_cast<unsigned char>(expression[i])))
                    {
                        exponentDigits++;
                        i++;
                    }

                    if (exponentDigits == 0)
                        throw ExpressionError("Incorrect exponent", start + 1);
                }

                tokens.push_back(Token(
                    expression.substr(start, i - start),
                    start + 1, 0));

                continue;
            }

            if (std::isalpha(static_cast<unsigned char>(c)) || c == '_')
            {
                int start = i;

                while (i < static_cast<int>(expression.length()) &&
                    (std::isalnum(static_cast<unsigned char>(expression[i])) ||
                        expression[i] == '_'))
                {
                    i++;
                }

                std::string name = expression.substr(start, i - start);

                if (name == "ln")
                    tokens.push_back(Token(name, start + 1, 5));
                else
                    tokens.push_back(Token(name, start + 1, 1));

                continue;
            }

            if (c == '+' || c == '-' || c == '*' || c == '/')
            {
                tokens.push_back(Token(std::string(1, c), i + 1, 2));
                i++;
                continue;
            }

            if (c == '(')
            {
                tokens.push_back(Token("(", i + 1, 3));
                i++;
                continue;
            }

            if (c == ')')
            {
                tokens.push_back(Token(")", i + 1, 4));
                i++;
                continue;
            }

            throw ExpressionError("Unknown character", i + 1);
        }

        return tokens;
    }


    void Convert()
    {
        postfix.clear();

        std::vector<Token> tokens = Tokenize();

        TStack<Token> operators;

        bool expectingOperand = true;
        bool hasToken = false;

        int lastOperatorPosition = 1;

        for (int i = 0; i < static_cast<int>(tokens.size()); i++)
        {
            Token current = tokens[i];

            if (current.type == 0 || current.type == 1)
            {
                if (!expectingOperand)
                    throw ExpressionError(
                        "Missing operator", current.position);

                postfix.push_back(current);

                expectingOperand = false;
                hasToken = true;
            }

            else if (current.type == 5)
            {
                if (!expectingOperand)
                    throw ExpressionError(
                        "Missing operator before function",
                        current.position);

                if (i + 1 >= static_cast<int>(tokens.size()) ||
                    tokens[i + 1].type != 3)
                {
                    throw ExpressionError(
                        "Function must have parentheses",
                        current.position);
                }

                operators.Push(current);
                hasToken = true;
            }

            else if (current.type == 3)
            {
                if (!expectingOperand)
                    throw ExpressionError(
                        "Missing operator before parenthesis",
                        current.position);

                operators.Push(current);

                expectingOperand = true;
                hasToken = true;
            }

            else if (current.type == 4)
            {
                if (expectingOperand)
                    throw ExpressionError(
                        "Missing operand before closing parenthesis",
                        current.position);

                bool foundLeft = false;

                while (!operators.IsEmpty())
                {
                    if (operators.Top().type == 3)
                    {
                        operators.Pop();
                        foundLeft = true;
                        break;
                    }

                    postfix.push_back(operators.Pop());
                }

                if (!foundLeft)
                    throw ExpressionError(
                        "Unmatched closing parenthesis",
                        current.position);

                if (!operators.IsEmpty() &&
                    operators.Top().type == 5)
                {
                    postfix.push_back(operators.Pop());
                }

                expectingOperand = false;
            }

            else if (current.type == 2)
            {
                std::string op = current.value;

                if (expectingOperand)
                {
                    if (op != "-")
                        throw ExpressionError(
                            "Operator without left operand",
                            current.position);

                    op = "~";
                    current.value = "~";
                }

                while (!operators.IsEmpty() &&
                    operators.Top().type == 2)
                {
                    std::string topOp = operators.Top().value;

                    if (Priority(topOp) > Priority(op) ||
                        (Priority(topOp) == Priority(op) && op != "~"))
                    {
                        postfix.push_back(operators.Pop());
                    }
                    else
                    {
                        break;
                    }
                }

                operators.Push(current);

                expectingOperand = true;
                lastOperatorPosition = current.position;
            }
        }

        if (!hasToken)
            throw ExpressionError("Empty expression", 1);

        if (expectingOperand)
            throw ExpressionError(
                "Expression ends with operator",
                lastOperatorPosition);

        while (!operators.IsEmpty())
        {
            Token top = operators.Pop();

            if (top.type == 3)
                throw ExpressionError(
                    "Unmatched opening parenthesis",
                    top.position);

            postfix.push_back(top);
        }
    }


    std::vector<std::string> GetVariables() const
    {
        std::vector<std::string> variables;

        for (int i = 0; i < static_cast<int>(postfix.size()); i++)
        {
            if (postfix[i].type == 1)
            {
                bool found = false;

                for (int j = 0; j < static_cast<int>(variables.size()); j++)
                {
                    if (variables[j] == postfix[i].value)
                    {
                        found = true;
                        break;
                    }
                }

                if (!found)
                    variables.push_back(postfix[i].value);
            }
        }

        return variables;
    }


public:

    TPostfix(const std::string& expr)
    {
        expression = expr;
        Convert();
    }

    std::string GetExpression() const
    {
        return expression;
    }

    std::string GetPostfix() const
    {
        std::string result;

        for (int i = 0; i < static_cast<int>(postfix.size()); i++)
        {
            if (i > 0)
                result += " ";

            result += postfix[i].value;
        }

        return result;
    }


    double Calculate(const std::map<std::string, double>& variables) const
    {
        TStack<double> numbers;

        for (int i = 0; i < static_cast<int>(postfix.size()); i++)
        {
            Token current = postfix[i];

            if (current.type == 0)
            {
                double value;

                try
                {
                    value = std::stod(current.value);
                }
                catch (const std::out_of_range&)
                {
                    throw std::runtime_error("Number overflow");
                }

                if (!std::isfinite(value))
                    throw std::runtime_error("Number overflow");

                numbers.Push(value);
            }

            else if (current.type == 1)
            {
                if (variables.find(current.value) == variables.end())
                    throw std::runtime_error(
                        "Unknown variable: " + current.value);

                double value = variables.at(current.value);

                if (!std::isfinite(value))
                    throw std::runtime_error("Incorrect variable value");

                numbers.Push(value);
            }

            else if (current.value == "~")
            {
                if (numbers.Size() < 1)
                    throw std::runtime_error("Incorrect postfix expression");

                double a = numbers.Pop();

                numbers.Push(-a);
            }

            else if (current.value == "ln")
            {
                if (numbers.Size() < 1)
                    throw std::runtime_error("Incorrect postfix expression");

                double a = numbers.Pop();

                if (a <= 0)
                    throw std::runtime_error(
                        "Logarithm argument must be positive");

                numbers.Push(std::log(a));
            }

            else
            {
                if (numbers.Size() < 2)
                    throw std::runtime_error("Incorrect postfix expression");

                double b = numbers.Pop();
                double a = numbers.Pop();

                if (current.value == "+")
                    numbers.Push(a + b);

                else if (current.value == "-")
                    numbers.Push(a - b);

                else if (current.value == "*")
                    numbers.Push(a * b);

                else if (current.value == "/")
                {
                    if (b == 0)
                        throw std::runtime_error("Division by zero");

                    numbers.Push(a / b);
                }
            }

            if (!numbers.IsEmpty() &&
                !std::isfinite(numbers.Top()))
            {
                throw std::runtime_error("Calculation overflow");
            }
        }

        if (numbers.Size() != 1)
            throw std::runtime_error("Incorrect postfix expression");

        return numbers.Pop();
    }


    double Calculate() const
    {
        std::map<std::string, double> variables;

        std::vector<std::string> names = GetVariables();

        for (int i = 0; i < static_cast<int>(names.size()); i++)
        {
            double value;

            std::cout << "Enter " << names[i] << ": ";
            std::cin >> value;

            if (!std::cin || !std::isfinite(value))
                throw std::runtime_error("Incorrect variable value");

            variables[names[i]] = value;
        }

        return Calculate(variables);
    }
};
