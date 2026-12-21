#ifndef TPOSTFIX_H
#define TPOSTFIX_H

#include <string>
#include <vector>
#include <map>

struct PostfixError {
    std::string type;     
    std::string message;  
    int position;         
};

class TPostfix {
private:
    std::string infix;
    std::string postfix;
    std::vector<PostfixError> errors;

    void TokenizeAndValidate();
    int GetPriority(const std::string& token) const;
    bool IsOperator(const std::string& token) const;
    bool IsFunction(const std::string& token) const;

public:
    explicit TPostfix(const std::string& expression);

    std::string GetInfix() const;
    std::string GetPostfix();          
    const std::vector<PostfixError>& GetErrors() const;
    bool IsValid();

    std::vector<std::string> GetVariables();

    double Calculate(const std::map<std::string, double>& values);
    double Calculate();                
};

class PostfixException : public std::invalid_argument {
public:
    PostfixError error;
    PostfixException(const PostfixError& err)
        : std::invalid_argument(err.message + " (pos " + std::to_string(err.position + 1) + ")"),
          error(err) {}
};

#endif