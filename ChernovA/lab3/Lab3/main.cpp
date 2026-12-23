#include "TPostfix.h"
#include <iostream>
#include <string>

int main() {
    std::string formula;
    std::cout << "input yout formula: ";
    std::getline(std::cin, formula);

    try {
        TPostfix calculator(formula);
        std::cout << "Original: " << calculator.get_formula() << '\n';
        std::cout << "Postfix: " << calculator.get_postfix() << '\n';

        double result = calculator.calculate();  //здесь программа спрашивает значение x
        std::cout << "Result: " << result << '\n';
    }
    catch (const std::exception& error) {
        std::cout << error.what() << '\n';
    }

    return 0;
} //оставил самое главное чтобы было пощупать реализацию 
//умножение нельзя записать как 5a, необходимо 5 * a или 5*a