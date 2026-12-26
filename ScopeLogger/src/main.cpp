#include <chrono>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "src/channel.h"
#include "src/console_logger.h"
#include "src/csv_logger.h"
#include "src/data_logger.h"
#include "src/log_settings.h"
#include "src/logger.h"
#include "src/scope.h"
#include "src/settings_file.h"
#include "src/time_format.h"
#include "src/user_prompt.h"

namespace {

    // Settings for a 0 to 5 V signal. See HARDWARE.md, section 3.
    constexpr int kVoltDiv = 3;            // 200 mV per division
    constexpr double kProbeFactor = 10.0;  // set the probe switch to 10X

    // Creates the loggers that match the user's output choice.
    std::vector<std::unique_ptr<Logger>> MakeLoggers(OutputChoice output) {
        std::vector<std::unique_ptr<Logger>> loggers;
        if (output != OutputChoice::kCsv) {
            loggers.push_back(std::make_unique<ConsoleLogger>());
        }
        if (output != OutputChoice::kScreen) {
            const auto now = std::chrono::system_clock::now();
            const std::string file_name = FormatFileTime(now) + ".csv";
            loggers.push_back(std::make_unique<CsvLogger>(file_name));
            std::cout << "Saving to " << file_name << "\n";
        }
        return loggers;
    }

}  // namespace

int main() {
    try {
        const Channel channel_1(1, kVoltDiv, kProbeFactor);
        const Channel channel_2(2, kVoltDiv, kProbeFactor);
        Scope scope(channel_1, channel_2);
        std::cout << "Connected to Hantek 6022BE\n";

        const SettingsFile settings_file("settings.txt");
        const UserPrompt prompt(settings_file.Load());
        const LogSettings settings = prompt.AskForSettings();
        if (!settings_file.Save(settings)) {
            std::cout << "Could not save settings.txt, so these choices won't be "
                "remembered\n";
        }

        const auto loggers = MakeLoggers(settings.output);
        DataLogger data_logger(scope, prompt, settings, loggers);

        std::cout << "Logging. Press Q to stop.\n";
        const int readings_saved = data_logger.Run();
        std::cout << "Finished. Readings logged: " << readings_saved << "\n";
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}