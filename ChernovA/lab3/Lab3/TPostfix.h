#pragma once

#include "TStack.h"
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class TPostfix {
private:  //формулу, ОПЗ и служебные методы использует сам класс
    std::string formula;
    std::string postfix;

    bool is_letter(char symbol) const {
        return (symbol >= 'a' && symbol <= 'z') || (symbol >= 'A' && symbol <= 'Z');
    }  //проверяет, является ли символ латинской буквой

    int priority(char op) const {
        if (op == '+' || op == '-') {
            return 1;
        }

        if (op == '*' || op == '/') {
            return 2;
        }

        if (op == '~') {
            return 3;
        }

        return 0;
    }  //возвращает приоритет операции или 0 для другого символа

    void add_operator(char op) {
        if (op == '~') {
            postfix += "u-";
        }
        else if (op == '@') {
            postfix += "exp";
        }
        else {
            postfix += op;
        }

        postfix += ' ';
    }  //добавляет оператор и пробел в ОПЗ

    void make_postfix() {
        TStack<char> operators;
        TStack<int> brackets;  //храним позиции открывающих скобок для сообщений об ошибках
        bool need_number = true;
        int length = static_cast<int>(formula.size());  //приводим длину к int, чтобы length и i были одного типа
        int i = 0;

        while (i < length) {
            char symbol = formula[i];

            if (symbol == ' ') {
                i++;
                continue;
            }

            if (need_number) {
                if (symbol == '(') {
                    operators.push(symbol);
                    brackets.push(i);
                    i++;
                    continue;
                }

                if (symbol == '-') {
                    operators.push('~');  //унарный минус меняет знак следующего значения
                    i++;
                    continue;
                }

                if (is_letter(symbol)) {
                    std::string name;

                    while (i < length && (is_letter(formula[i]) || (formula[i] >= '0' && formula[i] <= '9'))) {
                        name += formula[i];
                        i++;
                    }

                    if (name == "exp") {
                        while (i < length && formula[i] == ' ') {
                            i++;
                        }

                        if (i == length || formula[i] != '(') {
                            throw std::invalid_argument("Expected ( after exp at position " + std::to_string(i + 1));
                        }

                        operators.push('@');  //в стеке @ обозначает функцию exp
                        continue;
                    }

                    postfix += name + ' ';
                    need_number = false;  //после переменной ждём оператор или закрывающую скобку
                    continue;
                }

                if (symbol < '0' || symbol > '9') {
                    throw std::invalid_argument("Expected a number at position " + std::to_string(i + 1));
                }

                bool has_dot = false;

                while (i < length) {
                    char current = formula[i];

                    if (current == '.') {
                        if (has_dot) {
                            throw std::invalid_argument("Extra dot at position " + std::to_string(i + 1));
                        }

                        if (i + 1 == length || formula[i + 1] < '0' || formula[i + 1] > '9') {
                            throw std::invalid_argument("Expected a digit at position " + std::to_string(i + 2));
                        }  //проверяем, что после точки есть цифра

                        has_dot = true;
                    }
                    else if (current < '0' || current > '9') {
                        break;
                    }

                    postfix += current;
                    i++;
                }

                postfix += ' ';
                need_number = false;
            }
            else {
                if (symbol == ')') {
                    while (!operators.empty() && operators.top() != '(') {
                        add_operator(operators.top());
                        operators.pop();
                    }

                    if (operators.empty()) {
                        throw std::invalid_argument("Unexpected ) at position " + std::to_string(i + 1));
                    }

                    operators.pop();  //убираем открывающую скобку
                    brackets.pop();  //убираем её позицию

                    if (!operators.empty() && operators.top() == '@') {
                        add_operator(operators.top());  //аргумент готов, теперь записываем exp
                        operators.pop();
                    }

                    i++;
                    continue;
                }

                int current = priority(symbol);
                if (current == 0 || symbol == '~') {
                    throw std::invalid_argument("Expected an operator at position " + std::to_string(i + 1));
                }

                while (!operators.empty() && priority(operators.top()) >= current) {
                    add_operator(operators.top());  //у скобки приоритет 0, через неё не проходим
                    operators.pop();
                }

                operators.push(symbol);
                need_number = true;
                i++;
            }
        }

        if (need_number) {
            throw std::invalid_argument("Expected a number at position " + std::to_string(length + 1));
        }

        while (!operators.empty()) {
            if (operators.top() == '(') {
                throw std::invalid_argument("Unclosed ( at position " + std::to_string(brackets.top() + 1));
            }

            add_operator(operators.top());
            operators.pop();
        }

        postfix.pop_back();  //убираем пробел в конце строки
    }  //строит ОПЗ, вызывается один раз при создании объекта

public:
    TPostfix(const std::string& text) {
        formula = text;
        make_postfix();
    }  //конструктор с параметром сохраняет формулу и строит ОПЗ

    std::string get_formula() const {
        return formula;
    }  //возвращает исходную формулу

    std::string get_postfix() const {
        return postfix;
    }  //возвращает формулу в виде ОПЗ

    double calculate(std::istream& input = std::cin, std::ostream& output = std::cout) const {
        TStack<double> numbers;
        std::vector<std::string> names;
        std::vector<double> values;  //значение переменной лежит под тем же индексом, что её имя
        std::istringstream postfix_input(postfix);
        std::string part;

        while (postfix_input >> part) {
            if (part == "u-") {
                double number = numbers.top();
                numbers.pop();
                numbers.push(-number);  //унарный минус меняет знак одного числа
                continue;
            }

            if (part == "exp") {
                double result = std::exp(numbers.top());
                if (!std::isfinite(result)) {
                    throw std::out_of_range("exp result is too large");
                }  //проверяем, что результат не стал бесконечностью

                numbers.pop();
                numbers.push(result);
                continue;
            }

            char op = part[0];
            if (is_letter(op)) {
                int count = static_cast<int>(names.size());
                int j = 0;

                while (j < count && names[j] != part) {
                    j++;
                }

                if (j == count) {
                    output << part << " = ";
                    std::string text;
                    if (!(input >> text)) {
                        throw std::invalid_argument("Expected a value for " + part);
                    }

                    std::istringstream value_input(text);
                    double value;
                    if (!(value_input >> value) || !value_input.eof()) {
                        throw std::invalid_argument("Invalid value for " + part);
                    }  //проверяем, что прочиталось всё значение

                    names.push_back(part);
                    values.push_back(value);
                }

                numbers.push(values[j]);
                continue;
            }

            if (priority(op) == 0) {
                std::istringstream number_input(part);
                double number;
                if (!(number_input >> number)) {
                    throw std::out_of_range("Number is too large");
                }

                numbers.push(number);
                continue;
            }

            double right = numbers.top();  //правый операнд лежит сверху
            numbers.pop();
            double left = numbers.top();
            numbers.pop();

            double result;

            if (op == '+') {
                result = left + right;
            }
            else if (op == '-') {
                result = left - right;
            }
            else if (op == '*') {
                result = left * right;
            }
            else {
                if (right == 0) {
                    throw std::domain_error("Division by zero");
                }

                result = left / right;
            }

            if (!std::isfinite(result)) {
                throw std::out_of_range("Result is too large");
            }  //проверяем результат перед добавлением в стек

            numbers.push(result);
        }

        return numbers.top();
    }  //вычисляет ОПЗ и запрашивает значения переменных
};