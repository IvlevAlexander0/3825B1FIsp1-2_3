#pragma once
#include <string>
#include <vector>
#include <map>

class TPostfix {
private:
    std::string infix;
    std::string postfix;
    std::vector<std::string> tokens;

    void tokenize();
    void insertImplicitMultiply();
    int priority(std::string op);
    bool isOperator(std::string s);
    bool isFunction(std::string s);
    bool isNumber(std::string s);
    bool isVariable(std::string s);

public:
    TPostfix(std::string expr);

    std::string getInfix();
    std::string getPostfix();

    void toPostfix();
    double calculate();
    double calculate(std::map<std::string, double> vars);
};