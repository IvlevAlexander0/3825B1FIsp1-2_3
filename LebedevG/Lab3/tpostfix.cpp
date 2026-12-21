#include "tpostfix.h"
#include "tstack.h"
#include <stdexcept>
#include <cctype>
#include <cmath>
#include <iostream>
#include <sstream>
#include <set>

namespace {
    bool IsNumberStart(char c) {
        return std::isdigit(static_cast<unsigned char>(c)) || c == '.';
    }

    bool IsIdentStart(char c) {
        return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
    }

    bool IsIdentChar(char c) {
        return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
    }
}

TPostfix::TPostfix(const std::string& expression) : infix(expression) {}

std::string TPostfix::GetInfix() const {
    return infix;
}

const std::vector<PostfixError>& TPostfix::GetErrors() const {
    return errors;
}

bool TPostfix::IsOperator(const std::string& token) const {
    return token == "+" || token == "-" || token == "*" || token == "/" || token == "u-";
}

bool TPostfix::IsFunction(const std::string& token) const {
    return token == "cos";
}

int TPostfix::GetPriority(const std::string& token) const {
    if (token == "u-") return 4; 
    if (token == "cos") return 3;
    if (token == "*" || token == "/") return 2;
    if (token == "+" || token == "-") return 1;
    return 0;
}

void TPostfix::TokenizeAndValidate() {
    errors.clear();

    struct Tok {
        std::string value;
        int pos;
        bool isNumber;
        bool isVariable;
        bool isFunction;
        bool isOperator;
        bool isParen;
    };

    std::vector<Tok> tokens;
    int n = static_cast<int>(infix.size());
    int i = 0;

    while (i < n) {
        char c = infix[i];
        if (std::isspace(static_cast<unsigned char>(c))) {
            ++i;
            continue;
        }

        int start = i;

        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            bool dotCount = 0;
            while (i < n && (std::isdigit(static_cast<unsigned char>(infix[i])) || infix[i] == '.')) {
                if (infix[i] == '.') {
                    if (dotCount) {
                        errors.push_back({"InvalidNumber", "Multiple decimal points in number", i});
                    }
                    dotCount = true;
                }
                ++i;
            }
            std::string num = infix.substr(start, i - start);
            if (num == ".") {
                errors.push_back({"InvalidNumber", "Single dot is not a number", start});
            }
            tokens.push_back({num, start, true, false, false, false, false});
            continue;
        }

        if (IsIdentStart(c)) {
            while (i < n && IsIdentChar(infix[i])) ++i;
            std::string id = infix.substr(start, i - start);
            if (id == "cos") {
                tokens.push_back({id, start, false, false, true, false, false});
            } else {
                tokens.push_back({id, start, false, true, false, false, false});
            }
            continue;
        }

        if (c == '+' || c == '-' || c == '*' || c == '/') {
            tokens.push_back({std::string(1, c), start, false, false, false, true, false});
            ++i;
            continue;
        }

        if (c == '(' || c == ')') {
            tokens.push_back({std::string(1, c), start, false, false, false, false, true});
            ++i;
            continue;
        }

        errors.push_back({"UnknownSymbol", std::string("Unknown symbol '") + c + "'", start});
        ++i;
    }

    if (tokens.empty()) {
        errors.push_back({"EmptyExpression", "Expression is empty", 0});
        return;
    }

    std::vector<Tok> finalTokens;
    bool expectOperand = true;
    TStack<int> parenStack;

    for (size_t idx = 0; idx < tokens.size(); ++idx) {
        Tok t = tokens[idx];

        if (t.isNumber || t.isVariable) {
            if (!expectOperand) {
                errors.push_back({"MissingOperator", "Missing operator before '" + t.value + "'", t.pos});
            }
            finalTokens.push_back(t);
            expectOperand = false;
        } else if (t.isFunction) {
            if (!expectOperand) {
                errors.push_back({"MissingOperator", "Missing operator before function", t.pos});
            }
            if (idx + 1 >= tokens.size() || tokens[idx + 1].value != "(") {
                errors.push_back({"FunctionSyntax", "Function 'cos' must be followed by '('", t.pos});
            }
            finalTokens.push_back(t);
            expectOperand = true;
        } else if (t.isOperator) {
            if (t.value == "-" && expectOperand) {
                t.value = "u-";
                finalTokens.push_back(t);
                expectOperand = true; 
            } else {
                if (expectOperand) {
                    errors.push_back({"MissingOperand", "Operator '" + t.value + "' without left operand", t.pos});
                }
                finalTokens.push_back(t);
                expectOperand = true;
            }
        } else if (t.value == "(") {
            if (!expectOperand) {
                errors.push_back({"MissingOperator", "Missing operator before '('", t.pos});
            }
            finalTokens.push_back(t);
            parenStack.Push(t.pos);
            expectOperand = true;
        } else if (t.value == ")") {
            if (expectOperand) {
                errors.push_back({"MissingOperand", "Missing operand before ')'", t.pos});
            }
            if (parenStack.IsEmpty()) {
                errors.push_back({"UnmatchedParenthesis", "Extra closing parenthesis ')'", t.pos});
            } else {
                parenStack.Pop();
            }
            finalTokens.push_back(t);
            expectOperand = false;
        }
    }

    if (expectOperand) {
        int pos = finalTokens.empty() ? 0 : finalTokens.back().pos;
        errors.push_back({"MissingOperand", "Expression ends with missing operand", pos});
    }

    while (!parenStack.IsEmpty()) {
        int pos = parenStack.Pop();
        errors.push_back({"UnmatchedParenthesis", "Unclosed opening parenthesis '('", pos});
    }

    if (!errors.empty()) {
        return;
    }

    std::ostringstream out;
    TStack<std::string> opStack;
    bool firstOut = true;

    auto appendToken = [&](const std::string& s) {
        if (!firstOut) out << ' ';
        out << s;
        firstOut = false;
    };

    for (size_t idx = 0; idx < finalTokens.size(); ++idx) {
        const Tok& t = finalTokens[idx];

        if (t.isNumber || t.isVariable) {
            appendToken(t.value);
        } else if (t.isFunction) {
            opStack.Push(t.value);
        } else if (t.value == "(") {
            opStack.Push(t.value);
        } else if (t.value == ")") {
            while (!opStack.IsEmpty() && opStack.Top() != "(") {
                appendToken(opStack.Pop());
            }
            if (!opStack.IsEmpty() && opStack.Top() == "(") {
                opStack.Pop();
            }
            if (!opStack.IsEmpty() && IsFunction(opStack.Top())) {
                appendToken(opStack.Pop());
            }
        } else if (IsOperator(t.value)) {
            while (!opStack.IsEmpty() && opStack.Top() != "(") {
                const std::string& top = opStack.Top();
                bool topIsOpOrFunc = IsOperator(top) || IsFunction(top);
                if (!topIsOpOrFunc) break;

                bool rightAssoc = (t.value == "u-" || t.value == "cos");
                if ((!rightAssoc && GetPriority(top) >= GetPriority(t.value)) ||
                    (rightAssoc && GetPriority(top) > GetPriority(t.value))) {
                    appendToken(opStack.Pop());
                } else {
                    break;
                }
            }
            opStack.Push(t.value);
        }
    }

    while (!opStack.IsEmpty()) {
        appendToken(opStack.Pop());
    }

    postfix = out.str();
}

std::string TPostfix::GetPostfix() {
    TokenizeAndValidate();
    if (!errors.empty()) {
        throw PostfixException(errors.front());
    }
    return postfix;
}

bool TPostfix::IsValid() {
    TokenizeAndValidate();
    return errors.empty();
}

std::vector<std::string> TPostfix::GetVariables() {
    if (postfix.empty() && errors.empty()) {
        TokenizeAndValidate();
    }
    std::set<std::string> vars;
    std::istringstream iss(postfix);
    std::string tok;
    while (iss >> tok) {
        if (tok == "+" || tok == "-" || tok == "*" || tok == "/" ||
            tok == "u-" || tok == "cos" || std::isdigit(static_cast<unsigned char>(tok[0])) || tok[0] == '.') {
            continue;
        }
        vars.insert(tok);
    }
    return std::vector<std::string>(vars.begin(), vars.end());
}

double TPostfix::Calculate(const std::map<std::string, double>& values) {
    std::string rpn = GetPostfix(); 

    TStack<double> st;
    std::istringstream iss(rpn);
    std::string tok;

    while (iss >> tok) {
        if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
            if (st.GetSize() < 2) {
                throw std::runtime_error("Not enough operands for operator " + tok);
            }
            double b = st.Pop();
            double a = st.Pop();
            if (tok == "+") st.Push(a + b);
            else if (tok == "-") st.Push(a - b);
            else if (tok == "*") st.Push(a * b);
            else {
                if (b == 0.0) throw std::domain_error("Division by zero");
                st.Push(a / b);
            }
        } else if (tok == "u-") {
            if (st.IsEmpty()) throw std::runtime_error("Not enough operands for unary minus");
            double a = st.Pop();
            st.Push(-a);
        } else if (tok == "cos") {
            if (st.IsEmpty()) throw std::runtime_error("Not enough operands for cos");
            double a = st.Pop();
            st.Push(std::cos(a));
        } else if (std::isdigit(static_cast<unsigned char>(tok[0])) || tok[0] == '.') {
            st.Push(std::stod(tok));
        } else {
            auto it = values.find(tok);
            if (it == values.end()) {
                throw std::invalid_argument("Value for variable '" + tok + "' is not provided");
            }
            st.Push(it->second);
        }
    }

    if (st.GetSize() != 1) {
        throw std::runtime_error("Invalid RPN expression");
    }
    return st.Pop();
}

double TPostfix::Calculate() {
    std::vector<std::string> vars = GetVariables();
    std::map<std::string, double> values;
    for (const auto& v : vars) {
        std::cout << "Enter value for " << v << ": ";
        double val;
        if (!(std::cin >> val)) {
            throw std::runtime_error("Invalid input for variable " + v);
        }
        values[v] = val;
    }
    return Calculate(values);
}