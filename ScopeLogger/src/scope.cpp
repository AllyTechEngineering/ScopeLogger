#include "src/scope.h"

#include <windows.h>

#include <stdexcept>

#include "hantek/HTMarch.h"

Scope::Scope() {
    if (dsoOpenDevice(0) != 1) {
        throw std::runtime_error("Hantek 6022BE not found");
    }
    dsoGetCalLevel(0, cal_levels_, 32);
}