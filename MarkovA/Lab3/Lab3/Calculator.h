#pragma once

#include <iostream>     
#include <forward_list> 
#include <string>       
#include <vector>       
#include <utility>      
#include <stdexcept>    
#include <cmath>       

template <class ValType>
class TStack {
private:
    std::forward_list<ValType> data; // Контейнер элементов (вершина стека — начало списка)
    size_t size;                     // Счетчик элементов (у forward_list нет своего метода size())

public:
    TStack();

    size_t GetSize() const;
    bool IsEmpty() const;
    void Push(const ValType& val);
    void Pop();
    const ValType& Top() const;

    bool operator==(const TStack& s) const;
    bool operator!=(const TStack& s) const;
};

class TPostfix {
private:
    std::string infix;                       // Исходное выражение (инфиксная форма без пробелов)
    std::string postfix;                     // Готовая строка в обратной польской записи
    std::vector<std::string> postfixLexemes; // ОПЗ в виде отдельных лексем (нужно для корректного вычисления)

    int GetPriority(const std::string& op) const; // Возвращает приоритет операции/функции
    bool IsOperator(char c) const;                // Проверяет, является ли символ бинарным оператором
    bool IsDigit(char c) const;                   // Проверяет, является ли символ цифрой
    bool IsLetter(char c) const;                  // Проверяет, является ли символ латинской буквой

public:
    TPostfix(const std::string& str);

    std::string GetInfix() const;
    std::string GetPostfix() const;
    std::string ToPostfix();

    double Calculate(std::istream& istr = std::cin, std::ostream& ostr = std::cout) const;
    double Calculate(const std::vector<std::pair<std::string, double>>& values) const;
};

template <class ValType>
TStack<ValType>::TStack() : size(0) {}

template <class ValType>
size_t TStack<ValType>::GetSize() const {
    return size;
}

template <class ValType>
bool TStack<ValType>::IsEmpty() const {
    return data.empty();
}

template <class ValType>
void TStack<ValType>::Push(const ValType& val) {
    data.push_front(val);
    size++;
}

template <class ValType>
void TStack<ValType>::Pop() {
    if (IsEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    data.pop_front();
    size--;
}

template <class ValType>
const ValType& TStack<ValType>::Top() const {
    if (IsEmpty()) {
        throw std::out_of_range("Stack is empty");
    }
    return data.front();
}

template <class ValType>
bool TStack<ValType>::operator==(const TStack& s) const {
    return (size == s.size) && (data == s.data);
}

template <class ValType>
bool TStack<ValType>::operator!=(const TStack& s) const {
    return !(*this == s);
}


TPostfix::TPostfix(const std::string& str) : infix(str) {
    ToPostfix();
}

int TPostfix::GetPriority(const std::string& op) const {
    if (op == "(") return 0;                 // Минимальный приоритет, чтобы не выталкивалась операторами
    if (op == "+" || op == "-") return 1;    // Сложение и вычитание
    if (op == "*" || op == "/") return 2;    // Умножение и деление
    if (op == "~") return 3;                 // Унарный минус (обозначен как '~')
    if (op == "ln") return 4;                // Наивысший приоритет у функции ln
    return -1;                               // Не является оператором
}

bool TPostfix::IsOperator(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

std::string TPostfix::GetInfix() const {
    return infix;
}

std::string TPostfix::GetPostfix() const {
    return postfix;
}

bool TPostfix::IsDigit(char c) const {
    return c >= '0' && c <= '9';
}

bool TPostfix::IsLetter(char c) const {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

std::string TPostfix::ToPostfix() {
    if (infix.empty()) {
        throw std::invalid_argument("Empty string (pos 0)");
    }

    std::vector<std::string> lexemes;          
    TStack<std::pair<std::string, size_t>> st;

    // true  -> ожидается операнд, функция 'ln', '(' или унарный минус '-'
    // false -> ожидается бинарный оператор или ')'
    bool flag_operand = true;
    int i = 0;
    int n = infix.size();

    while (i < n) {
        if (IsDigit(infix[i])) {
            if (!flag_operand) {
                throw std::invalid_argument("Expected operator (pos " + std::to_string(i) + ")");
            }

            size_t start = i;
            bool hasDot = false;
            while (i < n && (IsDigit(infix[i]) || infix[i] == '.')) {
                if (infix[i] == '.') {
                    if (hasDot) {
                        throw std::invalid_argument("Invalid number (pos " + std::to_string(i) + ")");
                    }
                    hasDot = true;
                }
                i++;
            }

            if (infix[i - 1] == '.') {
                throw std::invalid_argument("Invalid number (pos " + std::to_string(i - 1) + ")");
            }

            lexemes.push_back(infix.substr(start, i - start)); 
            flag_operand = false;
        }

        else if (IsLetter(infix[i]) || infix[i] == '_') {
            if (!flag_operand) {
                throw std::invalid_argument("Expected operator (pos " + std::to_string(i) + ")");
            }

            size_t start = i;
            while (i < n && (IsLetter(infix[i]) || IsDigit(infix[i]) || infix[i] == '_')) {
                i++;
            }
            std::string lexeme = infix.substr(start, i - start);

            if (lexeme == "ln") {
                if (i >= n || infix[i] != '(') {
                    throw std::invalid_argument("Expected '(' after 'ln' (pos " + std::to_string(i) + ")");
                }
                st.Push({ "ln", start }); 
            }
            else {
                lexemes.push_back(lexeme); 
                flag_operand = false;      
            }
        }
        else if (infix[i] == '(') {
            if (!flag_operand) {
                throw std::invalid_argument("Expected operator (pos " + std::to_string(i) + ")");
            }
            st.Push({ "(", i }); 
            i++;
        }
        else if (infix[i] == ')') {
            if (flag_operand) {
                throw std::invalid_argument("Expected operand before ')' (pos " + std::to_string(i) + ")");
            }

            while (!st.IsEmpty() && st.Top().first != "(") {
                lexemes.push_back(st.Top().first);
                st.Pop();
            }

            if (st.IsEmpty()) {
                throw std::invalid_argument("Unmatched ')' (pos " + std::to_string(i) + ")");
            }
            st.Pop(); 

            if (!st.IsEmpty() && st.Top().first == "ln") {
                lexemes.push_back("ln");
                st.Pop();
            }
            i++; 
        }
        else if (IsOperator(infix[i])) {
            if (infix[i] == '-' && flag_operand) {
                st.Push({ "~", i }); 
            }
            else {
                if (flag_operand) {
                    throw std::invalid_argument("Unexpected operator (pos " + std::to_string(i) + ")");
                }

                std::string op(1, infix[i]);
                while (!st.IsEmpty() && GetPriority(st.Top().first) >= GetPriority(op)) {
                    lexemes.push_back(st.Top().first);
                    st.Pop();
                }
                st.Push({ op, i });
                flag_operand = true;
            }
            i++;
        }
        else {
            throw std::invalid_argument("Invalid character (pos " + std::to_string(i) + ")");
        }
    }

    while (!st.IsEmpty()) {
        if (st.Top().first == "(") {
            throw std::invalid_argument("Unmatched '(' (pos " + std::to_string(st.Top().second) + ")");
        }
        lexemes.push_back(st.Top().first);
        st.Pop();
    }

    if (flag_operand) {
        throw std::invalid_argument("Expected operand at end (pos " + std::to_string(n) + ")");
    }

    postfixLexemes = lexemes;
    postfix.clear();
    for (size_t k = 0; k < postfixLexemes.size(); k++) {
        if (k > 0) {
            postfix += ' ';
        }
        postfix += postfixLexemes[k];
    }

    return postfix;
}

double TPostfix::Calculate(const std::vector<std::pair<std::string, double>>& values) const {
    TStack<double> valStack; 

    for (size_t i = 0; i < postfixLexemes.size(); i++) {
        const std::string& lexeme = postfixLexemes[i];

        if (lexeme == "~") {
            double val = valStack.Top();
            valStack.Pop();
            valStack.Push(-val);
        }
        else if (lexeme == "ln") {
            double val = valStack.Top();
            valStack.Pop();
            if (val <= 0.0) {
                throw std::invalid_argument("Argument of ln must be positive");
            }
            valStack.Push(std::log(val));
        }
        else if (lexeme == "+" || lexeme == "-" || lexeme == "*" || lexeme == "/") {
            double right = valStack.Top();
            valStack.Pop();
            double left = valStack.Top();
            valStack.Pop();

            if (lexeme == "+") {
                valStack.Push(left + right);
            }
            else if (lexeme == "-") {
                valStack.Push(left - right);
            }
            else if (lexeme == "*") {
                valStack.Push(left * right);
            }
            else if (lexeme == "/") {
                if (right == 0.0) {
                    throw std::runtime_error("Division by zero");
                }
                valStack.Push(left / right);
            }
        }
        else if (IsDigit(lexeme[0])) {
            valStack.Push(std::stod(lexeme));
        }
        else {
            bool found = false;
            for (size_t j = 0; j < values.size(); j++) {
                if (values[j].first == lexeme) {
                    valStack.Push(values[j].second);
                    found = true;
                    break;
                }
            }
            if (!found) {
                throw std::invalid_argument("Value for variable '" + lexeme + "' is not provided");
            }
        }
    }

    return valStack.Top();
}

double TPostfix::Calculate(std::istream& istr, std::ostream& ostr) const {
    std::vector<std::pair<std::string, double>> values;

    for (size_t i = 0; i < postfixLexemes.size(); i++) {
        const std::string& lexeme = postfixLexemes[i];

        if (GetPriority(lexeme) == -1 && !IsDigit(lexeme[0])) {
            bool exists = false;
            for (size_t j = 0; j < values.size(); j++) {
                if (values[j].first == lexeme) {
                    exists = true;
                    break;
                }
            }

            if (!exists) {
                double val = 0.0;
                ostr << "Enter " << lexeme << ": ";
                if (!(istr >> val)) {
                    throw std::invalid_argument("Invalid input for variable '" + lexeme + "'");
                }
                values.push_back({ lexeme, val });
            }
        }
    }

    return Calculate(values);
}