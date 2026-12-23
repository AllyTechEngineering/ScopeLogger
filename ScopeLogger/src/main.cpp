#include <iostream>
#include <stdexcept>
#include "src/scope.h"

int main() {
    try {
        Scope scope;
        std::cout << "Conntected to Hantek 6022BE\n";
    }
    catch (const std::runtime_error& error) {
        std::cout << "Error: " << error.what() << "\n";
        return 1;
}
    return 0;
}