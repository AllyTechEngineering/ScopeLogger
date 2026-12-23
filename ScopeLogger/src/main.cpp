#include <chrono>
#include <exception>
#include <iostream>

#include "src/capture.h"
#include "src/channel.h"
#include "src/console_logger.h"
#include "src/logger.h"
#include "src/reading.h"
#include "src/scope.h"

int main() {
    try {
        const Channel channel_1(1, 5, 1.0);  // 1 V per division, 1X probe
        const Channel channel_2(2, 5, 1.0);

        Scope scope(channel_1, channel_2);
        std::cout << "Connected to Hantek 6022BE\n";

        ConsoleLogger console_logger;
        Logger& logger = console_logger;

        const Capture capture = scope.TakeSamples();

        Reading reading;
        reading.time = std::chrono::system_clock::now();

        reading.channel = scope.channel_1().number();
        reading.volts = scope.channel_1().AverageVolts(capture.channel_1);
        logger.Write(reading);

        reading.channel = scope.channel_2().number();
        reading.volts = scope.channel_2().AverageVolts(capture.channel_2);
        logger.Write(reading);
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}