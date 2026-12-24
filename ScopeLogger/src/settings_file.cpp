#include "src/settings_file.h"

#include <charconv>
#include <fstream>
#include <string>

namespace {

    std::string ToText(ChannelChoice choice) {
        switch (choice) {
        case ChannelChoice::kChannel1:
            return "1";
        case ChannelChoice::kChannel2:
            return "2";
        case ChannelChoice::kBoth:
            break;
        }
        return "both";
    }

    std::string ToText(OutputChoice choice) {
        switch (choice) {
        case OutputChoice::kScreen:
            return "screen";
        case OutputChoice::kCsv:
            return "csv";
        case OutputChoice::kBoth:
            break;
        }
        return "both";
    }

    // Changes number only if text is a whole number above zero.
    void ReadNumber(const std::string& text, int& number) {
        int value = 0;
        const char* const end = text.data() + text.size();
        const auto result = std::from_chars(text.data(), end, value);
        if (result.ec == std::errc() && result.ptr == end && value > 0) {
            number = value;
        }
    }

    void ReadChannels(const std::string& text, ChannelChoice& channels) {
        if (text == "1") channels = ChannelChoice::kChannel1;
        if (text == "2") channels = ChannelChoice::kChannel2;
        if (text == "both") channels = ChannelChoice::kBoth;
    }

    void ReadOutput(const std::string& text, OutputChoice& output) {
        if (text == "screen") output = OutputChoice::kScreen;
        if (text == "csv") output = OutputChoice::kCsv;
        if (text == "both") output = OutputChoice::kBoth;
    }

}  // namespace

SettingsFile::SettingsFile(const std::string& file_name)
    : file_name_(file_name) {
}

LogSettings SettingsFile::Load() const {
    LogSettings settings;
    std::ifstream file(file_name_);
    std::string line;
    while (std::getline(file, line)) {
        const auto equals = line.find('=');
        if (equals == std::string::npos) continue;
        const std::string name = line.substr(0, equals);
        const std::string value = line.substr(equals + 1);
        if (name == "channels") ReadChannels(value, settings.channels);
        if (name == "output") ReadOutput(value, settings.output);
        if (name == "logging_seconds") ReadNumber(value, settings.logging_seconds);
        if (name == "seconds_between_readings") {
            ReadNumber(value, settings.seconds_between_readings);
        }
    }
    return settings;
}

bool SettingsFile::Save(const LogSettings& settings) const {
    std::ofstream file(file_name_);
    file << "channels=" << ToText(settings.channels) << "\n"
        << "output=" << ToText(settings.output) << "\n"
        << "logging_seconds=" << settings.logging_seconds << "\n"
        << "seconds_between_readings=" << settings.seconds_between_readings
        << "\n";
    file.close();
    return !file.fail();
}