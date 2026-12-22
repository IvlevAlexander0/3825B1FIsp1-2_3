#include "TPostfix.h"
#include "TStack.h"
#include <sstream>
#include <cctype>
#include <cmath>
#include <set>
using namespace std;
//конструктор
TPostfix::TPostfix(const string& ex) {
    expr = ex;
    if (expr.empty()) {
        throw invalid_argument("Expression is empty. Position: 1");
    }
    convToPost();
}
//возвращает исходное выражение
string TPostfix::getExpr() const {
    return expr;
}
//возвращает выражение в ОПЗ
string TPostfix::getPost() const {
    string result;
    for (int i = 0; i < post.size(); i++) {
        if (!result.empty()) {
            result += " ";
        }
        result += post[i];
    }
    return result;
}
//возвращает список переменных
vector<string> TPostfix::getVar() const {
    return var;
}
//приоритет операторов
int TPostfix::prior(const string& op) const {
    if (op == "exp") {
        return 4;
    }
    if (op == "~") {
        return 3;
    }
    if (op == "*" || op == "/") {
        return 2;
    }
    if (op == "+" || op == "-") {
        return 1;
    }
    return 0;
}
//перевод выражения в обратную польскую запись
void TPostfix::convToPost() {
    struct Token {
        string val;
        int pos;
        int type;
    };
    //типы токенов:
    // 0 - число
    // 1 - переменная
    // 2 - оператор
    // 3 - открывающая скобка
    // 4 - закрывающая скобка
    // 5 - функция exp
    vector<Token> tokens;
    //1 - разделение выражения на элементы
    for (int i = 0; i < static_cast<int>(expr.size());) {
        char c = expr[i];
        if (isspace(static_cast<unsigned char>(c))) {
            ++i;
            continue;
        }
        //число
        if (isdigit(static_cast<unsigned char>(c)) || c == '.') {
            int start = i;
            bool hasDigit = false;
            bool hasDot = false;
            while (i < static_cast<int>(expr.size())) {
                char current = expr[i];
                if (isdigit(static_cast<unsigned char>(current))) {
                    hasDigit = true;
                    ++i;
                }
                else if (current == '.' && !hasDot) {
                    hasDot = true;
                    ++i;
                }
                else {
                    break;
                }
            }
            string num = expr.substr(start, i - start);
            if (!hasDigit) {
                throw invalid_argument("Incorrect number. Position: " + to_string(start + 1));
            }
            tokens.push_back({ num, start, 0 });
            continue;
        }
        //переменная или функция exp
        if (isalpha(static_cast<unsigned char>(c)) || c == '_') {
            int start = i;
            while (i < static_cast<int>(expr.size())) {
                char current = expr[i];
                if (isalnum(static_cast<unsigned char>(current)) || current == '_') {
                    ++i;
                }
                else {
                    break;
                }
            }
            string name = expr.substr(start, i - start);
            if (name == "EXP" || name == "exp" ||
                name == "Exp" || name == "eXp" ||
                name == "exP" || name == "EXp" ||
                name == "eXP" || name == "ExP") {
                tokens.push_back({ "exp", start, 5 });
            }
            else {
                tokens.push_back({ name, start, 1 });
            }
            continue;
        }
        //операторы и скобки
        if (c == '+' || c == '-' || c == '*' || c == '/') {
            tokens.push_back({string(1, c), i, 2 });
            ++i;
            continue;
        }
        if (c == '(') {
            tokens.push_back({ "(", i, 3 });
            ++i;
            continue;
        }
        if (c == ')') {
            tokens.push_back({ ")", i, 4 });
            ++i;
            continue;
        }
        throw invalid_argument("Unknown symbol. Position: " + to_string(i + 1));
    }
    if (tokens.empty()) {
        throw invalid_argument("Expression is empty. Position: 1");
    }
    //2 - проверка порядка токенов и перевод в ОПЗ
    TStack<Token> operators;
    bool needOper = true;
    int brackCount = 0;
    set<string> uniVar;
    for (int i = 0; i < static_cast<int>(tokens.size()); ++i) {
        Token token = tokens[i];
        //число
        if (token.type == 0) {
            if (!needOper) {
                throw invalid_argument("Missing operator. Position: " + to_string(token.pos + 1));
            }
            post.push_back(token.val);
            needOper = false;
        }
        //переменная
        else if (token.type == 1) {
            if (!needOper) {
                throw invalid_argument("Missing operator. Position: " + to_string(token.pos + 1));
            }
            post.push_back(token.val);
            uniVar.insert(token.val);
            needOper = false;
        }
        //функция exp
        else if (token.type == 5) {
            if (!needOper) {
                throw invalid_argument("Missing operator before EXP. Position: " + to_string(token.pos + 1));
            }
            if (i + 1 >= static_cast<int>(tokens.size()) || tokens[i + 1].type != 3) {
                throw invalid_argument("EXP requires parentheses. Position: " + to_string(token.pos + 1));
            }
            operators.push(token);
        }
        //открывающая скобка
        else if (token.type == 3) {
            if (!needOper) {
                throw invalid_argument("Missing operator before bracket. Position: " + to_string(token.pos + 1));
            }
            operators.push(token);
            ++brackCount;
        }
        //закрывающая скобка
        else if (token.type == 4) {
            if (needOper) {
                throw invalid_argument("Missing operand. Position: " + to_string(token.pos + 1));
            }
            while (!operators.isEmpty() && operators.top().type != 3) {
                Token op = operators.pop();
                post.push_back(op.val);
            }
            if (operators.isEmpty()) {
                throw invalid_argument("Extra closing bracket. Position: " + to_string(token.pos + 1));
            }
            operators.pop();
            --brackCount;
            //если перед скобками была функция exp, переносим её в выходную запись.
            if (!operators.isEmpty() && operators.top().type == 5) {
                Token function = operators.pop();
                post.push_back(function.val);
            }
            needOper = false;
        }
        //операторы
        else if (token.type == 2) {
            string op = token.val;
            //унарный минус
            if (op == "-" && needOper) {
                op = "~";
                Token unary = { op, token.pos, 2 };
                operators.push(unary);
                continue;
            }
            if (needOper) {
                throw invalid_argument("Operator without left operand. Position: " + to_string(token.pos + 1));
            }
            while (!operators.isEmpty() && operators.top().type == 2 && prior(operators.top().val) >= prior(op)) {
                Token top = operators.pop();
                post.push_back(top.val);
            }
            Token current = { op, token.pos, 2 };
            operators.push(current);
            needOper = true;
        }
    }
    //проверяем, не осталось ли выражение незавершённым
    if (needOper) {
        throw invalid_argument("Expression ends with an operator or missing operand. Position: " + to_string(expr.size() + 1));
    }
    //переносим оставшиеся операторы
    while (!operators.isEmpty()) {
        Token op = operators.pop();
        if (op.type == 3) {
            throw invalid_argument("Missing closing bracket. Position: " + to_string(op.pos + 1));
        }
        post.push_back(op.val);
    }
    if (brackCount != 0) {
        throw invalid_argument("Incorrect brackets");
    }
    var.assign(uniVar.begin(), uniVar.end());
    //3 - проверка количества операндов в ОПЗ
    int stackSize = 0;
    for (int i = 0; i < post.size(); i++) {
        string token = post[i];
        if (token == "~" || token == "exp") {
            if (stackSize < 1) {
                throw invalid_argument("Incorrect unary operation");
            }
        }
        else if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (stackSize < 2) {
                throw invalid_argument("Incorrect binary operation");
            }
            --stackSize;
        }
        else {
            ++stackSize;
        }
    }
    if (stackSize != 1) {
        throw invalid_argument("Incorrect arithmetic expression");
    }
}
//вычисление выражения
double TPostfix::calculate(const map<string, double>& val) const {
    TStack<double> num;
    for (int i = 0; i < post.size(); i++) {
        string token = post[i];
        //число или переменная
        if (token != "+" && token != "-" && token != "*" && token != "/" && token != "~" && token != "exp") {
            bool isNumber = true;
            for (int j = 0; j < token.size(); j++) {
                char c = token[j];
                if (!isdigit(static_cast<unsigned char>(c)) && c != '.') {
                    isNumber = false;
                    break;
                }
            }
            if (isNumber) {
                num.push(stod(token));
            }
            else {
                map<string, double>::const_iterator it = val.find(token);
                if (it == val.end()) {
                    throw invalid_argument("Value for variable " + token + " is missing");
                }
                num.push(it->second);
            }
        }
        //унарный минус
        else if (token == "~") {
            double a = num.pop();
            num.push(-a);
        }
        //функция exp
        else if (token == "exp") {
            double a = num.pop();
            num.push(exp(a));
        }
        //бинарные операции
        else {
            double b = num.pop();
            double a = num.pop();
            if (token == "+") {
                num.push(a + b);
            }
            else if (token == "-") {
                num.push(a - b);
            }
            else if (token == "*") {
                num.push(a * b);
            }
            else if (token == "/") {
                if (b == 0.0) {
                    throw runtime_error("Division by zero");
                }
                num.push(a / b);
            }
        }
    }
    return num.pop();
}
