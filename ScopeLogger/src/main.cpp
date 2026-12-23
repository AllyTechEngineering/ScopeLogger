#include <algorithm>
#include <iostream>
#include <stdexcept>

#include "src/capture.h"
#include "src/scope.h"
#include "src/scope_settings.h"

int main() {
    try {
        Scope scope;
        std::cout << "Connected to Hantek 6022BE\n";

        const ScopeSettings settings;
        const Capture capture = scope.ReadSamples(settings);

        const auto [lowest, highest] =
            std::minmax_element(capture.samples.begin(), capture.samples.end());
        std::cout << "Samples: " << capture.samples.size() << "\n";
        std::cout << "Lowest:  " << *lowest << "\n";
        std::cout << "Highest: " << *highest << "\n";
    }
    catch (const std::runtime_error& error) {
        std::cout << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}