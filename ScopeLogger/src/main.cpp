#include <chrono>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "src/capture.h"
#include "src/channel.h"
#include "src/console_logger.h"
#include "src/csv_logger.h"
#include "src/logger.h"
#include "src/reading.h"
#include "src/scope.h"
#include "src/time_format.h"

int main() {
    try {
        const Channel channel_1(1, 5, 1.0);  // 1 V per division, 1X probe
        const Channel channel_2(2, 5, 1.0);

        Scope scope(channel_1, channel_2);
        std::cout << "Connected to Hantek 6022BE\n";

        const auto now = std::chrono::system_clock::now();
        const std::string file_name = FormatFileTime(now) + ".csv";

        std::vector<std::unique_ptr<Logger>> loggers;
        loggers.push_back(std::make_unique<ConsoleLogger>());
        loggers.push_back(std::make_unique<CsvLogger>(file_name));

        const Capture capture = scope.TakeSamples();

        Reading reading_1;
        reading_1.time = now;
        reading_1.channel = scope.channel_1().number();
        reading_1.volts = scope.channel_1().AverageVolts(capture.channel_1);

        Reading reading_2;
        reading_2.time = now;
        reading_2.channel = scope.channel_2().number();
        reading_2.volts = scope.channel_2().AverageVolts(capture.channel_2);

        for (const auto& logger : loggers) {
            logger->Write(reading_1);
            logger->Write(reading_2);
        }
        std::cout << "Saved " << file_name << "\n";
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}