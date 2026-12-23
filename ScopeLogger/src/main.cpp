#include <algorithm>
#include <exception>
#include <iostream>

#include "src/capture.h"
#include "src/scope.h"
#include "src/scope_settings.h"
#include "src/voltage_converter.h"

int main() {
    try {
        Scope scope;
        const VoltageConverter converter(1.0);

        const ScopeSettings settings;
        const Capture capture = scope.ReadSamples(settings);

        const short highest =
            *std::max_element(capture.samples.begin(), capture.samples.end());
        std::cout << "Highest: " << converter.ToVolts(highest, settings) << " V\n";
        std::cout << "Average: " << converter.AverageVolts(capture) << " V\n";
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}