#include <iostream>

#include "calculator.hpp"
#include "factorial.hpp"

int main() {
    std::cout << "start main()\n";
    std::cout << "2 + 2 = " << add(2, 2) << "\n";
    std::cout << "5! = " << factorial(5) << " (runtime)\n";
    std::cout << "5! = " << factorial_constexpr(5) << " (compile-time)\n";
    std::cout << "end main()\n";
    return 0;
}