#include "TPostfix.h"
#include "TStack.h"
#include <sstream>
#include <cctype>
#include <cmath>
#include <iostream>

TPostfix::TPostfix(std::string expr) {
    infix = expr;
}

std::string TPostfix::getInfix() {
    return infix;
}

std::string TPostfix::getPostfix() {
    return postfix;
}

bool TPostfix::isOperator(std::string s) {
    if (s == "+" || s == "-" || s == "*" || s == "/" || s == "u-") return true;
    return false;
}

bool TPostfix::isFunction(std::string s) {
    if (s == "sin") return true;
    return false;
}

bool TPostfix::isNumber(std::string s) {
    if (s.empty()) return false;
    std::istringstream iss(s);
    double d;
    iss >> d;
    if (iss.fail()) return false;
    return iss.eof();
}

bool TPostfix::isVariable(std::string s) {
    if (s.empty()) return false;
    if (!isalpha((unsigned char)s[0])) return false;
    for (int i = 0; i < (int)s.size(); i++) {
        if (!isalnum((unsigned char)s[i]) && s[i] != '_') return false;
    }
    if (s == "sin" || s == "cos" || s == "ln" || s == "exp") return false;
    return true;
}

int TPostfix::priority(std::string op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "u-") return 3;
    return 0;
}

void TPostfix::tokenize() {
    tokens.clear();
    int i = 0;
    int n = infix.size();

    while (i < n) {
        char c = infix[i];

        if (isspace((unsigned char)c)) {
            i++;
            continue;
        }

        if (isdigit((unsigned char)c) || c == '.') {
            int start = i;
            while (i < n && (isdigit((unsigned char)infix[i]) || infix[i] == '.')) {
                i++;
            }
            tokens.push_back(infix.substr(start, i - start));
            continue;
        }

        if (isalpha((unsigned char)c)) {
            int start = i;
            while (i < n && (isalnum((unsigned char)infix[i]) || infix[i] == '_')) {
                i++;
            }
            tokens.push_back(infix.substr(start, i - start));
            continue;
        }

        if (c == '(' || c == ')' || c == '+' || c == '-' || c == '*' || c == '/') {
            std::string t(1, c);
            tokens.push_back(t);
            i++;
            continue;
        }

        std::cout << "Ошибка: недопустимый символ '" << c
            << "' в позиции " << i << std::endl;
        tokens.clear();
        return;
    }
}

void TPostfix::insertImplicitMultiply() {
    if (tokens.empty()) return;

    std::vector<std::string> result;

    for (int i = 0; i < (int)tokens.size(); i++) {
        std::string cur = tokens[i];

        if (i > 0) {
            std::string prev = tokens[i - 1];

            bool prevIsOperandEnd =
                isNumber(prev) || isVariable(prev) || prev == ")";

            bool curIsOperandStart =
                isNumber(cur) || isVariable(cur) || isFunction(cur) || cur == "(";

            if (prevIsOperandEnd && curIsOperandStart) {
                result.push_back("*");
            }
        }

        result.push_back(cur);
    }

    tokens = result;
}

void TPostfix::toPostfix() {
    tokenize();

    if (tokens.empty()) {
        std::cout << "Ошибка: пустое выражение" << std::endl;
        return;
    }

    insertImplicitMultiply();

    std::vector<std::string> output;
    TStack<std::string> ops(200);

    bool expectOperand = true;
    bool unaryMinusAllowed = true;

    for (int i = 0; i < (int)tokens.size(); i++) {
        std::string t = tokens[i];

        if (isNumber(t)) {
            if (!expectOperand) {
                std::cout << "Ошибка: лишний операнд в позиции " << i << std::endl;
                tokens.clear();
                return;
            }
            output.push_back(t);
            expectOperand = false;
            unaryMinusAllowed = false;
        }
        else if (isFunction(t)) {
            if (!expectOperand) {
                std::cout << "Ошибка: функция не на месте, позиция " << i << std::endl;
                tokens.clear();
                return;
            }
            ops.push(t);
            if (i + 1 >= (int)tokens.size() || tokens[i + 1] != "(") {
                std::cout << "Ошибка: после функции ожидается '(' в позиции " << i << std::endl;
                tokens.clear();
                return;
            }
            unaryMinusAllowed = true;
        }
        else if (isVariable(t)) {
            if (!expectOperand) {
                std::cout << "Ошибка: лишняя переменная в позиции " << i << std::endl;
                tokens.clear();
                return;
            }
            output.push_back(t);
            expectOperand = false;
            unaryMinusAllowed = false;
        }
        else if (t == "(") {
            ops.push(t);
            expectOperand = true;
            unaryMinusAllowed = true;
        }
        else if (t == ")") {
            if (expectOperand) {
                std::cout << "Ошибка: пустые скобки в позиции " << i << std::endl;
                tokens.clear();
                return;
            }

            while (!ops.isEmpty() && ops.top() != "(") {
                output.push_back(ops.pop());
            }

            if (ops.isEmpty()) {
                std::cout << "Ошибка: лишняя ')' в позиции " << i << std::endl;
                tokens.clear();
                return;
            }

            ops.pop(); // '('

            if (!ops.isEmpty() && isFunction(ops.top())) {
                output.push_back(ops.pop());
            }

            expectOperand = false;
            unaryMinusAllowed = false;
        }
        else if (t == "-" && expectOperand && unaryMinusAllowed) {
            // Унарный минус — кладём "u-" в стек как оператор с приоритетом 3
            ops.push("u-");
            expectOperand = true;
            unaryMinusAllowed = true;
        }
        else if (isOperator(t)) {
            if (expectOperand) {
                std::cout << "Ошибка: оператор без операнда в позиции " << i << std::endl;
                tokens.clear();
                return;
            }

            while (!ops.isEmpty() && isOperator(ops.top()) &&
                priority(ops.top()) >= priority(t)) {
                output.push_back(ops.pop());
            }

            ops.push(t);
            expectOperand = true;
            unaryMinusAllowed = true;
        }
        else {
            std::cout << "Ошибка: неизвестный токен '" << t << "' в позиции " << i << std::endl;
            tokens.clear();
            return;
        }
    }

    if (expectOperand) {
        std::cout << "Ошибка: выражение обрывается оператором" << std::endl;
        tokens.clear();
        return;
    }

    while (!ops.isEmpty()) {
        if (ops.top() == "(") {
            std::cout << "Ошибка: не закрыта скобка" << std::endl;
            tokens.clear();
            return;
        }
        output.push_back(ops.pop());
    }

    postfix = "";
    for (int i = 0; i < (int)output.size(); i++) {
        if (i > 0) postfix += " ";
        postfix += output[i];
    }

    tokens = output;
}

double TPostfix::calculate() {
    std::map<std::string, double> vars;

    for (int i = 0; i < (int)tokens.size(); i++) {
        std::string t = tokens[i];
        if (isVariable(t)) {
            if (vars.find(t) == vars.end()) {
                std::cout << "Введите значение " << t << " = ";
                double v;
                std::cin >> v;
                vars[t] = v;
            }
        }
    }

    return calculate(vars);
}

double TPostfix::calculate(std::map<std::string, double> vars) {
    if (tokens.empty()) {
        std::cout << "Ошибка: выражение не переведено в ОПЗ" << std::endl;
        return 0;
    }

    TStack<double> st(200);

    for (int i = 0; i < (int)tokens.size(); i++) {
        std::string t = tokens[i];

        if (isNumber(t)) {
            double d;
            std::istringstream iss(t);
            iss >> d;
            st.push(d);
        }
        else if (t == "u-") {
            if (st.isEmpty()) {
                std::cout << "Ошибка: нет операнда для унарного минуса" << std::endl;
                return 0;
            }
            double a = st.pop();
            st.push(-a);
        }
        else if (isFunction(t)) {
            if (st.isEmpty()) {
                std::cout << "Ошибка: нет аргумента для " << t << std::endl;
                return 0;
            }
            double a = st.pop();
            st.push(sin(a));
        }
        else if (isVariable(t)) {
            if (vars.find(t) == vars.end()) {
                std::cout << "Ошибка: нет значения для " << t << std::endl;
                return 0;
            }
            st.push(vars[t]);
        }
        else if (isOperator(t)) {
            if (st.size() < 2) {
                std::cout << "Ошибка: недостаточно операндов для " << t << std::endl;
                return 0;
            }
            double b = st.pop();
            double a = st.pop();

            if (t == "+") st.push(a + b);
            else if (t == "-") st.push(a - b);
            else if (t == "*") st.push(a * b);
            else if (t == "/") {
                if (b == 0) {
                    std::cout << "Ошибка: деление на ноль" << std::endl;
                    return 0;
                }
                st.push(a / b);
            }
        }
        else {
            std::cout << "Ошибка: неизвестный токен " << t << std::endl;
            return 0;
        }
    }

    if (st.size() != 1) {
        std::cout << "Ошибка: некорректное выражение" << std::endl;
        return 0;
    }

    return st.pop();
}