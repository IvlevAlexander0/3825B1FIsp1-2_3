#pragma once
#include <string>
#include <vector>
#include <map>
#include <stdexcept>
using namespace std;
class TPostfix {
private:
    string expr;             //исходное выражение
    vector<string> post;   //выражение в ОПЗ
    vector<string> var; //список переменных
public:
    //конструктор
    TPostfix(const string& ex);
    //возвращает исходное выражение
    string getExpr() const;
    //возвращает выражение в ОПЗ
    string getPost() const;
    //возвращает список переменных
    vector<string> getVar() const;
    //вычисляет выражение
    double calculate(const map<string, double>& values) const;
private:
    //разбор и перевод выражения в ОПЗ
    void convToPost();
    //проверка и получение приоритета оператора
    int prior(const string& op) const;
};