#include <windows.h>

#include <iostream>

#include "hantek/HTMarch.h"

int main() {
    short result = dsoOpenDevice(0);

    if (result == 1) {
        std::cout << "Connected to Hantek 6022BE\n";
    }
    else {
        std::cout << "Hantek 6022BE not found\n";
    }
    return 0;
}