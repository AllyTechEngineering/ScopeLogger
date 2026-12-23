#include "src/console_logger.h"

#include <format>
#include <iostream>

#include "src/time_format.h"

void ConsoleLogger::Write(const Reading& reading) {
    std::cout << std::format("{}  {:.1f} s  CH{}  {:.2f} V\n",
        FormatLocalTime(reading.time),
        reading.seconds_since_start, reading.channel,
        reading.volts);
}