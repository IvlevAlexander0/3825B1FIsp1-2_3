//#include "TPostfix.h"
//#include <iostream>
//#include <map>
//#include <limits>
//using namespace std;
//int main() {
//    try {
//        string expres;
//        cout << "Enter arithmetic expression: ";
//        getline(cin, expres);
//        //создаём объект для обработки выражения
//        TPostfix calculator(expres);
//        //выводим исходное выражение
//        cout << "\nOriginal expression: " << calculator.getExpr() << '\n';
//        //выводим обратную польскую запись
//        cout << "Postfix expression: " << calculator.getPost() << '\n';
//        //получаем список переменных
//        vector<string> variables = calculator.getVar();
//        //создаём таблицу значений переменных
//        map<string, double> values;
//        //запрашиваем значения переменных
//        for (int i = 0; i < variables.size(); i++) {
//            string variable = variables[i];
//            cout << "Enter value for " << variable << ": ";
//            double val;
//            if (!(cin >> val)) {
//                throw invalid_argument("Incorrect variable value");
//            }
//            values[variable] = val;
//        }
//        //вычисляем результат
//        double result = calculator.calculate(values);
//        cout << "\nResult: " << result << '\n';
//    }
//    catch (const exception& error) {
//        cout << "\nError: " << error.what() << '\n';
//    }
//    return 0;
//}
