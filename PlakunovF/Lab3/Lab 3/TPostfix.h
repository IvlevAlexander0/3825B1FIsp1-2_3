#pragma once
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <cmath>
#include <cctype>
#include <stdexcept>
#include "TStack.h"

class TPostfix {
private:
    std::string str;                    // исходное выражение
    std::string rpn;                    // обратная польская запись (строкой)
    std::vector<std::string> tokens;    // лексемы инфиксной записи
    std::vector<std::string> rpnTokens; // лексемы в постфиксной форме
    std::vector<std::string> names;     // имена переменных
    std::map<std::string, double> vars; // значения переменных

    int prio(const std::string& op) const {
        if (op == "(") {
            return 0;
        }
        if (op == "+" || op == "-") {
            return 1;
        }
        if (op == "*" || op == "/") {
            return 2;
        }
        if (op == "~" || op == "exp") {
            return 3;
        }
        return -1;
    }

    bool isOperator(const std::string& t) const {
        if (t == "+" || t == "-" || t == "*" || t == "/" || t == "~" || t == "exp") {
            return true;
        }
        return false;
    }

    bool hasVarName(const std::string& name) const {
        for (size_t k = 0; k < names.size(); k++) {
            if (names[k] == name) {
                return true;
            }
        }
        return false;
    }

    void readNumber(int len, int& i, int& wait) {
        if (wait == 1) {
            throw std::invalid_argument("Нет знака перед числом, позиция " + std::to_string(i));
        }

        int start = i;
        bool dot = false;

        while (i < len) {
            char ch = str[i];
            if (isdigit((unsigned char)ch)) {
                i++;
            }
            else if (ch == '.') {
                if (dot) {
                    throw std::invalid_argument("Вторая точка в числе, позиция " + std::to_string(i));
                }
                dot = true;
                i++;
            }
            else {
                break;
            }
        }

        if (str[i - 1] == '.') {
            throw std::invalid_argument("Точка в конце числа, позиция " + std::to_string(i - 1));
        }

        tokens.push_back(str.substr(start, i - start));
        wait = 1;
    }

    void readWord(int len, int& i, int& wait) {
        if (wait == 1) {
            throw std::invalid_argument("Нет знака перед переменной или функцией, позиция " + std::to_string(i));
        }

        int start = i;
        while (i < len && (isalnum((unsigned char)str[i]) || str[i] == '_')) {
            i++;
        }

        std::string word = str.substr(start, i - start);

        if (word == "exp") {
            int pos = i;
            while (pos < len && str[pos] == ' ') {
                pos++;
            }
            if (pos >= len || str[pos] != '(') {
                throw std::invalid_argument("После exp должна быть '(', позиция " + std::to_string(pos));
            }
            tokens.push_back("exp");
            wait = 2;
        }
        else {
            tokens.push_back(word);
            if (!hasVarName(word)) {
                names.push_back(word);
            }
            wait = 1;
        }
    }

    void parse() {
        tokens.clear();
        names.clear();

        int len = (int)str.size();
        if (len == 0) {
            throw std::invalid_argument("Пустая строка, позиция 0");
        }

        int skobki = 0;
        // 0 - ждем число/переменную/скобку/унарный минус
        // 1 - ждем оператор или закрывающую скобку
        // 2 - только что был оператор или exp, ждем операнд/скобку
        int wait = 0;

        int i = 0;
        while (i < len) {
            char ch = str[i];

            if (ch == ' ') {
                i++;
            }
            else if (isdigit((unsigned char)ch)) {
                readNumber(len, i, wait);
            }
            else if (isalpha((unsigned char)ch) || ch == '_') {
                readWord(len, i, wait);
            }
            else if (ch == '(') {
                if (wait == 1) {
                    throw std::invalid_argument("Нет знака перед '(', позиция " + std::to_string(i));
                }
                tokens.push_back("(");
                skobki++;
                wait = 0;
                i++;
            }
            else if (ch == ')') {
                if (wait != 1) {
                    throw std::invalid_argument("Неправильная ')', позиция " + std::to_string(i));
                }
                skobki--;
                if (skobki < 0) {
                    throw std::invalid_argument("Лишняя ')', позиция " + std::to_string(i));
                }
                tokens.push_back(")");
                wait = 1;
                i++;
            }
            else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
                if (ch == '-' && (wait == 0 || wait == 2)) {
                    tokens.push_back("~"); // унарный минус
                    wait = 2;
                }
                else {
                    if (wait != 1) {
                        throw std::invalid_argument("Лишний или неверный знак '" + std::string(1, ch) + "', позиция " + std::to_string(i));
                    }
                    tokens.push_back(std::string(1, ch));
                    wait = 2;
                }
                i++;
            }
            else {
                throw std::invalid_argument("Непонятный символ '" + std::string(1, ch) + "', позиция " + std::to_string(i));
            }
        }

        if (skobki > 0) {
            throw std::invalid_argument("Не закрыта скобка '(', позиция " + std::to_string(len));
        }
        if (wait != 1) {
            throw std::invalid_argument("Выражение обрывается на операторе, позиция " + std::to_string(len - 1));
        }
    }

    void makeRpn() {
        rpn = "";
        rpnTokens.clear();
        TStack<std::string> st((int)tokens.size() + 1);

        for (size_t i = 0; i < tokens.size(); i++) {
            std::string t = tokens[i];

            if (t == "(") {
                st.Push(t);
            }
            else if (t == ")") {
                while (!st.IsEmpty() && st.Top() != "(") {
                    rpnTokens.push_back(st.Pop());
                }
                st.Pop();

                if (!st.IsEmpty() && st.Top() == "exp") {
                    rpnTokens.push_back(st.Pop());
                }
            }
            else if (isOperator(t)) {
                if (t == "~" || t == "exp") {
                    st.Push(t);
                }
                else {
                    while (!st.IsEmpty() && st.Top() != "(" &&
                        prio(st.Top()) >= prio(t)) {
                        rpnTokens.push_back(st.Pop());
                    }
                    st.Push(t);
                }
            }
            else {
                rpnTokens.push_back(t);
            }
        }

        while (!st.IsEmpty()) {
            rpnTokens.push_back(st.Pop());
        }

        for (size_t i = 0; i < rpnTokens.size(); i++) {
            if (rpnTokens[i] == "~") {
                rpn += "~";
            }
            else {
                rpn += rpnTokens[i];
            }
            if (i + 1 < rpnTokens.size()) {
                rpn += " ";
            }
        }
    }

    void applyOp(const std::string& op, TStack<double>& st) const {
        if (op == "+") {
            double b = st.Pop();
            double a = st.Pop();
            st.Push(a + b);
        }
        else if (op == "-") {
            double b = st.Pop();
            double a = st.Pop();
            st.Push(a - b);
        }
        else if (op == "*") {
            double b = st.Pop();
            double a = st.Pop();
            st.Push(a * b);
        }
        else if (op == "/") {
            double b = st.Pop();
            double a = st.Pop();
            if (b == 0.0) {
                throw std::runtime_error("Деление на ноль");
            }
            st.Push(a / b);
        }
        else if (op == "~") {
            double a = st.Pop();
            st.Push(-a);
        }
        else if (op == "exp") {
            double a = st.Pop();
            st.Push(std::exp(a));
        }
    }

public:
    TPostfix(std::string s = "") {
        str = s;
        parse();
        makeRpn();
    }

    std::string GetInfix() const {
        return str;
    }

    std::string GetPostfix() const {
        return rpn;
    }

    std::vector<std::string> GetOperands() const {
        return names;
    }

    double Calculate() {
        vars.clear();
        for (size_t i = 0; i < names.size(); i++) {
            double x = 0.0;
            std::cout << "Введите " << names[i] << ": ";
            std::cin >> x;
            vars[names[i]] = x;
        }
        return Calculate(vars);
    }

    double Calculate(const std::map<std::string, double>& givenVars) {
        TStack<double> st((int)rpnTokens.size() + 1);

        for (size_t i = 0; i < rpnTokens.size(); i++) {
            std::string t = rpnTokens[i];

            if (isOperator(t)) {
                applyOp(t, st);
            }
            else if (isdigit((unsigned char)t[0])) {
                st.Push(std::stod(t));
            }
            else {
                auto it = givenVars.find(t);
                if (it == givenVars.end()) {
                    throw std::invalid_argument("Нет значения для переменной " + t);
                }
                st.Push(it->second);
            }
        }

        return st.Pop();
    }
};