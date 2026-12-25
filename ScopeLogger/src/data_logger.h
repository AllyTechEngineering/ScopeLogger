#ifndef SCOPELOGGER_SRC_DATA_LOGGER_H_
#define SCOPELOGGER_SRC_DATA_LOGGER_H_

#include <chrono>
#include <memory>
#include <vector>

#include "src/channel.h"
#include "src/log_settings.h"
#include "src/logger.h"
#include "src/scope.h"
#include "src/user_prompt.h"

// Runs one logging session, from the first reading to the last.
class DataLogger {
public:
    DataLogger(Scope& scope, const UserPrompt& prompt,
        const LogSettings& settings,
        const std::vector<std::unique_ptr<Logger>>& loggers);

    // Logs until the time is up or the user presses Q.
    // Returns how many readings were saved.
    int Run();

private:
    // Takes one burst and saves a reading for each chosen channel.
    void SaveReadings(double seconds_since_start);

    // Averages one channel's samples and sends the result to every logger.
    void SaveReading(const Channel& channel, const std::vector<short>& samples,
        double seconds_since_start);

    // Waits until the given time. Returns false if the user presses Q first.
    bool WaitUntil(std::chrono::steady_clock::time_point time) const;

    Scope& scope_;
    const UserPrompt& prompt_;
    LogSettings settings_;
    const std::vector<std::unique_ptr<Logger>>& loggers_;
    int readings_saved_ = 0;
};

#endif  // SCOPELOGGER_SRC_DATA_LOGGER_H_
