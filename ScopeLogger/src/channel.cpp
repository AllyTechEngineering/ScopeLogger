#include "channel.h"

#include <array>
#include <stdexcept>
#include <vector>

namespace {

    // Volts per division for each Hantek setting number, 0 to 7.
    constexpr std::array<double, 8> kVoltsPerDivision = { 0.02, 0.05, 0.1, 0.2,
                                                         0.5,  1.0,  2.0, 5.0 };
    // 256 levels over 8 divisions. See HARDWARE.md, section 2.
    constexpr double kCountsPerDivision = 32.0;

}  // namespace

Channel::Channel(int number, int volt_div, double probe_factor)
    : number_(number), volt_div_(volt_div), probe_factor_(probe_factor) {
}

int Channel::number() const { return number_; }

int Channel::volt_div() const { return volt_div_; }

double Channel::ToVolts(short raw) const {
    const double volts_per_division = kVoltsPerDivision.at(volt_div_);
    return raw * volts_per_division / kCountsPerDivision * probe_factor_;
}

double Channel::AverageVolts(const std::vector<short>& samples) const {
    if (samples.empty()) {
        throw std::invalid_argument("No samples to average");
    }

    double total = 0.0;
    for (const short raw : samples) {
        total += ToVolts(raw);
    }
    return total / static_cast<double>(samples.size());
}