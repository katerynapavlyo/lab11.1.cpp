#include "TFraction.hpp"

#include <iostream>
#include <stdexcept>

int main() {
    TFraction f{3, 75};
    f.add(0, 50);
    std::cout << f.toString() << '\n';

    f.sub(5, 0);
    std::cout << f.toString() << '\n';

    const TFraction cf{10, 5};
    std::cout << cf.getWhole() << ' ' << cf.getFrac() << ' ' << cf.toString() << '\n';

    try {
        f.setFrac(150);
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }
    std::cout << f.toString() << '\n';

    return 0;
}