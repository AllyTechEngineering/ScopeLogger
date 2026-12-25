#include "src/data_logger.h"

#include <chrono>
#include <memory>
#include <thread>
#include <vector>

#include "src/capture.h"
#include "src/reading.h"

namespace {

    // How often to check for the stop key while waiting.
    constexpr std::chrono::milliseconds kKeyCheckInterval(50);

}  // namespace

DataLogger::DataLogger(Scope& scope, const UserPrompt& prompt,
    const LogSettings& settings,
    const std::vector<std::unique_ptr<Logger>>& loggers)
    : scope_(scope), prompt_(prompt), settings_(settings), loggers_(loggers) {
}

int DataLogger::Run() {
    readings_saved_ = 0;
    const auto start = std::chrono::steady_clock::now();
    const auto end = start + std::chrono::seconds(settings_.logging_seconds);
    const auto interval =
        std::chrono::seconds(settings_.seconds_between_readings);

    auto next_reading = start;
    bool keep_going = true;
    while (keep_going && next_reading <= end) {
        const std::chrono::duration<double> elapsed =
            std::chrono::steady_clock::now() - start;
        SaveReadings(elapsed.count());
        next_reading += interval;
        if (next_reading <= end) {
            keep_going = WaitUntil(next_reading);
        }
    }
    return readings_saved_;
}

void DataLogger::SaveReadings(double seconds_since_start) {
    const Capture capture = scope_.TakeSamples();
    if (settings_.channels != ChannelChoice::kChannel2) {
        SaveReading(scope_.channel_1(), capture.channel_1, seconds_since_start);
    }
    if (settings_.channels != ChannelChoice::kChannel1) {
        SaveReading(scope_.channel_2(), capture.channel_2, seconds_since_start);
    }
}

void DataLogger::SaveReading(const Channel& channel,
    const std::vector<short>& samples,
    double seconds_since_start) {
    Reading reading;
    reading.time = std::chrono::system_clock::now();
    reading.seconds_since_start = seconds_since_start;
    reading.channel = channel.number();
    reading.volts = channel.AverageVolts(samples);

    for (const auto& logger : loggers_) {
        logger->Write(reading);
    }
    ++readings_saved_;
}

bool DataLogger::WaitUntil(std::chrono::steady_clock::time_point time) const {
    while (std::chrono::steady_clock::now() < time) {
        if (prompt_.StopRequested()) {
            return false;
        }
        std::this_thread::sleep_for(kKeyCheckInterval);
    }
    return true;
}