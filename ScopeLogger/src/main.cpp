#include <exception>
#include <iostream>

#include "src/capture.h"
#include "src/channel.h"
#include "src/scope.h"

int main() {
    try {
        const Channel channel_1(1, 5, 1.0);  // 1 V per division, 1X probe
        const Channel channel_2(2, 5, 1.0);

        Scope scope(channel_1, channel_2);
        std::cout << "Connected to Hantek 6022BE\n";

        const Capture capture = scope.TakeSamples();
        std::cout << "Channel 1 average: "
            << scope.channel_1().AverageVolts(capture.channel_1) << " V\n";
        std::cout << "Channel 2 average: "
            << scope.channel_2().AverageVolts(capture.channel_2) << " V\n";
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}