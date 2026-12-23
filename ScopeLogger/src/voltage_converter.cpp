#include "src/voltage_converter.h"

#include <array>
#include <stdexcept>

namespace {

    // Volts per division for each Hantek setting, 0 to 7.
    constexpr std::array<double, 8> kVoltsPerDivision = { 0.02, 0.05, 0.1, 0.2,
                                                         0.5,  1.0,  2.0, 5.0 };
    // Not yet confirmed with a multimeter.
    constexpr double kCountsPerDivision = 32.0;

}  // namespace

VoltageConverter::VoltageConverter(double probe_factor)
    : probe_factor_(probe_factor) {
}

double VoltageConverter::ToVolts(short raw,
    const ScopeSettings& settings) const {
    const double volts_per_division = kVoltsPerDivision.at(settings.volt_div);
    return raw * volts_per_division / kCountsPerDivision * probe_factor_;
}

double VoltageConverter::AverageVolts(const Capture& capture) const {
    if (capture.samples.empty()) {
        throw std::runtime_error("The capture has no samples");
    }
    double total = 0.0;
    for (const short raw : capture.samples) {
        total += ToVolts(raw, capture.settings);
    }
    return total / capture.samples.size();
}