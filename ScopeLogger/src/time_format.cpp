#include "src/time_format.h"

#include <chrono>
#include <format>
#include <string>

namespace {

    // Converts to the laptop's time zone and drops fractions of a second.
    auto ToLocalTime(std::chrono::system_clock::time_point time) {
        return std::chrono::zoned_time(
            std::chrono::current_zone(),
            std::chrono::floor<std::chrono::seconds>(time));
    }

}  // namespace

std::string FormatLocalTime(std::chrono::system_clock::time_point time) {
    return std::format("{:%Y-%m-%d %H:%M:%S}", ToLocalTime(time));
}

std::string FormatFileTime(std::chrono::system_clock::time_point time) {
    return std::format("{:%Y-%m-%d_%H%M%S}", ToLocalTime(time));
}