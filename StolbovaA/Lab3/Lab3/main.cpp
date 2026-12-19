#include <iostream>
#include <string>
#include "tpostfix.h"

int main() {
    std::string str;
    std::cout << "Enter expression (+ - * /, brackets, unary minus, sin): ";
    std::getline(std::cin, str);

    try {
        TPostfix p(str);
        std::cout << "Infix: " << p.GetInfix() << std::endl;
        std::cout << "Postfix: " << p.GetPostfix() << std::endl;
        std::cout << "Result: " << p.Calculate() << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}
