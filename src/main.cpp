#include <iostream>
#include <vector>

auto main() -> int {
    std::cout << "start main()\n";
    const std::vector<int> numbers{1, 2, 3};
    for (const int number : numbers) {
        std::cout << number << ' ';
    }
    std::cout << "\nend main()\n";
    return 0;
}
