#include "pch.h"
#include "tpostfix.h"
#include "tstack.h"
#include <cmath>
#include <stdexcept>
#include <utility>

static void Fail(const std::string& text, int index) {    // бросает исключение - вид ошибки и номер символа
    throw std::invalid_argument(text + ". Position: " + std::to_string(index + 1));
}

TPostfix::TPostfix(const std::string& str) : infix(str) {
    ToPostfix();
}

int TPostfix::GetPriority(const std::string& op) const {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "~") return 3;
    return 0;
}

bool TPostfix::IsDigit(char c) const {
    return c >= '0' && c <= '9';
}

bool TPostfix::IsLetter(char c) const {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

std::string TPostfix::GetInfix() const {
    return infix;
}

std::string TPostfix::GetPostfix() const {
    std::string result;
    for (size_t i = 0; i < postfix.size(); i++) {
        if (i > 0) {
            result += " ";
        }
        result += postfix[i];
    }
    return result;
}

std::vector<std::string> TPostfix::GetVariables() const {
    return variables;
}

std::string TPostfix::ToPostfix() {
    postfix.clear();
    variables.clear();

    if (infix.find_first_not_of(" \t") == std::string::npos) {
        Fail("Empty expression", 0);
    }

    
    TStack<std::pair<std::string, int> > st;      // в стеке лежат операции и скобки вместе с их позициями в строке
    int n = static_cast<int>(infix.size());
    int i = 0;
    bool needOperand = true;          // сейчас должен идти операнд, ( или sin
    bool unaryAllowed = true;         // унарный минус можно только в начале и после (

    while (i < n) {
        char c = infix[i];

        if (c == ' ' || c == '\t') {
            i++;
        }
        else if (IsDigit(c)) {
            if (!needOperand) {
                Fail("Missing operator", i);
            }
            int start = i;
            while (i < n && IsDigit(infix[i])) {
                i++;
            }
            if (i < n && infix[i] == '.') {
                if (i + 1 >= n || !IsDigit(infix[i + 1])) {
                    Fail("Invalid number", i);
                }
                i++;
                while (i < n && IsDigit(infix[i])) {
                    i++;
                }
            }
            postfix.push_back(infix.substr(start, i - start));
            needOperand = false;
            unaryAllowed = false;
        }
        else if (c == '.') {
            Fail("Invalid number", i);     // число не может начинаться с точки,  вторая точка в числе - ошибка
        }
        else if (IsLetter(c)) {
            int start = i;
            while (i < n && (IsLetter(infix[i]) || IsDigit(infix[i]))) {
                i++;
            }
            std::string name = infix.substr(start, i - start);
            if (!needOperand) {
                Fail("Missing operator", start);
            }
            if (name == "sin") {
                int j = i;
                while (j < n && (infix[j] == ' ' || infix[j] == '\t')) {
                    j++;
                }
                if (j >= n || infix[j] != '(') {
                    Fail("Function sin requires brackets", start);
                }
                st.Push(std::make_pair(name, start));
            }
            else {
                postfix.push_back(name);
                bool known = false;
                for (size_t k = 0; k < variables.size(); k++) {
                    if (variables[k] == name) {
                        known = true;
                    }
                }
                if (!known) {
                    variables.push_back(name);
                }
                needOperand = false;
            }
            unaryAllowed = false;
        }
        else if (c == '(') {
            if (!needOperand) {
                Fail("Missing operator", i);
            }
            st.Push(std::make_pair(std::string("("), i));
            unaryAllowed = true;
            i++;
        }
        else if (c == ')') {
            if (needOperand) {
                Fail("Missing operand", i);
            }
            while (!st.IsEmpty() && st.Top().first != "(") {
                postfix.push_back(st.Pop().first);
            }
            if (st.IsEmpty()) {
                Fail("Extra closing bracket", i);
            }
            st.Pop();               // убираем (
            if (!st.IsEmpty() && st.Top().first == "sin") {
                postfix.push_back(st.Pop().first);
            }
            needOperand = false;
            unaryAllowed = false;
            i++;
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            std::string op(1, c);
            if (needOperand) {
                if (c != '-') {
                    Fail("Missing operand", i);
                }
                if (!unaryAllowed) {
                    Fail("Unary minus is allowed only at the start or after '('", i);
                }
                st.Push(std::make_pair(std::string("~"), i));
                unaryAllowed = false;
            }
            else {
                while (!st.IsEmpty() && GetPriority(st.Top().first) >= GetPriority(op)) {
                    postfix.push_back(st.Pop().first);
                }
                st.Push(std::make_pair(op, i));
                needOperand = true;
                unaryAllowed = false;
            }
            i++;
        }
        else {
            Fail("Invalid character", i);
        }
    }

    if (needOperand) {
        Fail("Missing operand", n);
    }
    while (!st.IsEmpty()) {
        if (st.Top().first == "(") {
            Fail("Missing closing bracket", st.Top().second);
        }
        postfix.push_back(st.Pop().first);
    }

    return GetPostfix();
}

double TPostfix::Calculate(const std::map<std::string, double>& values) const {
    TStack<double> st;

    for (size_t i = 0; i < postfix.size(); i++) {
        const std::string& lexeme = postfix[i];

        if (lexeme == "~") {
            st.Push(-st.Pop());
        }
        else if (lexeme == "sin") {
            st.Push(std::sin(st.Pop()));
        }
        else if (lexeme == "+" || lexeme == "-" || lexeme == "*" || lexeme == "/") {
            double b = st.Pop();
            double a = st.Pop();
            if (lexeme == "+") {
                st.Push(a + b);
            }
            else if (lexeme == "-") {
                st.Push(a - b);
            }
            else if (lexeme == "*") {
                st.Push(a * b);
            }
            else {
                if (b == 0.0) {
                    throw std::runtime_error("Division by zero");
                }
                st.Push(a / b);
            }
        }
        else if (IsDigit(lexeme[0])) {
            st.Push(std::stod(lexeme));
        }
        else {
            std::map<std::string, double>::const_iterator it = values.find(lexeme);
            if (it == values.end()) {
                throw std::invalid_argument("Value for variable " + lexeme + " is missing");
            }
            st.Push(it->second);
        }
    }

    return st.Pop();
}

double TPostfix::Calculate(std::istream& istr, std::ostream& ostr) const {
    std::map<std::string, double> values;

    for (size_t i = 0; i < variables.size(); i++) {
        double value;
        ostr << "Enter " << variables[i] << ": ";
        if (!(istr >> value)) {
            throw std::runtime_error("Incorrect value of variable " + variables[i]);
        }
        values[variables[i]] = value;
    }

    return Calculate(values);
}
