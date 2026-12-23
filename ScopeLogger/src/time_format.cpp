#include "src/time_format.h"

#include <chrono>
#include <format>
#include <string>

std::string FormatLocalTime(std::chrono::system_clock::time_point time) {
    const auto whole_seconds = std::chrono::floor<std::chrono::seconds>(time);
    const std::chrono::zoned_time local_time(std::chrono::current_zone(),
        whole_seconds);
    return std::format("{:%Y-%m-%d %H:%M:%S}", local_time);
}