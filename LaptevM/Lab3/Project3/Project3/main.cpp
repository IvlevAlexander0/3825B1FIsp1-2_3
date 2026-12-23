#include "TPostfix.h"
#include <iostream>
#include <clocale>
int main() {
    std::string expr;
    setlocale(LC_ALL, "Russian");
    std::cout << "Введите выражение: ";
    std::getline(std::cin, expr);

    TPostfix tp(expr);

    std::cout << "Исходное выражение: " << tp.getInfix() << std::endl;

    tp.toPostfix();

    std::cout << "Обратная польская запись: " << tp.getPostfix() << std::endl;

    if (tp.getPostfix() != "") {
        double result = tp.calculate();
        std::cout << "Результат: " << result << std::endl;
    }

    return 0;
}