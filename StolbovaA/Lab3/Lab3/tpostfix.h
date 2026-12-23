#pragma once
#include <iostream>
#include <map>
#include <string>
#include <vector>

class TPostfix {
private:
    std::string infix;
    std::vector<std::string> postfix;
    std::vector<std::string> variables;

    int GetPriority(const std::string& op) const;
    bool IsDigit(char c) const;
    bool IsLetter(char c) const;

public:
    TPostfix(const std::string& str);

    std::string GetInfix() const;
    std::string GetPostfix() const;
    std::vector<std::string> GetVariables() const;
    std::string ToPostfix();
    double Calculate(std::istream& istr = std::cin, std::ostream& ostr = std::cout) const;
    double Calculate(const std::map<std::string, double>& values) const;
};
