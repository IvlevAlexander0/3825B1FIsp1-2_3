#include "tpostfix.h"

#include <iomanip>
#include <iostream>
#include <string>

int main()
{
    std::cout << "введите выражение: ";
    std::string expression;
    if (!std::getline(std::cin, expression)) {
        return 1;
    }

    try {
        TPostfix calculator(expression);
        std::cout << "исходное выражение: " << calculator.GetExpression() << '\n';
        std::cout << "обратная польская запись: " << calculator.GetPostfix() << '\n';

        double result = calculator.Evaluate(std::cin, std::cout);
        std::cout << "результат: " << std::setprecision(15) << result << '\n';
    } catch (const std::exception& error) {
        std::cerr << "ошибка: " << error.what() << '\n';
        return 1;
    }
}
