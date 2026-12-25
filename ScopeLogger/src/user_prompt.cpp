#include "src/user_prompt.h"

#include <conio.h>

#include <iostream>
#include <sstream>
#include <string>

namespace {

    constexpr int kChoiceCount = 3;
    constexpr int kMaxSeconds = 86400;  // one day

    // Asks until the user types a number from 1 to highest, or presses Enter.
    int AskNumber(const std::string& question, int last_answer, int highest) {
        while (true) {
            std::cout << question << " [" << last_answer << "]: ";
            std::string answer;
            std::getline(std::cin, answer);
            if (answer.empty()) {
                return last_answer;
            }

            std::istringstream stream(answer);
            int number = 0;
            stream >> number;

            const bool is_number = !stream.fail();
            const bool nothing_left_over = stream.eof();
            const bool in_range = number >= 1 && number <= highest;

            if (is_number && nothing_left_over && in_range) {
                return number;
            }
            std::cout << "Please enter a whole number from 1 to " << highest << "\n";
        }
    }

}  // namespace

UserPrompt::UserPrompt(const LogSettings& last_settings)
    : last_settings_(last_settings) {
}

LogSettings UserPrompt::AskForSettings() const {
    std::cout << "Press Enter to keep the value in [ ]\n";

    // The menus count from 1, but the enums count from 0.
    const int last_channels = static_cast<int>(last_settings_.channels) + 1;
    const int last_output = static_cast<int>(last_settings_.output) + 1;

    const int channels = AskNumber("Channels: 1 = CH1, 2 = CH2, 3 = both",
        last_channels, kChoiceCount);
    const int output = AskNumber("Output: 1 = screen, 2 = CSV, 3 = both",
        last_output, kChoiceCount);
    const int logging_seconds =
        AskNumber("Logging time in seconds", last_settings_.logging_seconds,
            kMaxSeconds);
    const int seconds_between_readings =
        AskNumber("Seconds between readings",
            last_settings_.seconds_between_readings, kMaxSeconds);

    LogSettings settings;
    settings.channels = static_cast<ChannelChoice>(channels - 1);
    settings.output = static_cast<OutputChoice>(output - 1);
    settings.logging_seconds = logging_seconds;
    settings.seconds_between_readings = seconds_between_readings;
    return settings;
}

bool UserPrompt::StopRequested() const {
    while (_kbhit()) {
        const int key = _getch();
        if (key == 'q' || key == 'Q') {
            return true;
        }
        if (key == 0 || key == 0xE0) {
            _getch();  // arrow and function keys send a second code: skip it
        }
    }
    return false;
}