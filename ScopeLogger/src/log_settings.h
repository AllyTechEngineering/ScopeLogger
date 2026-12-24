#ifndef SCOPELOGGER_SRC_LOG_SETTINGS_H_
#define SCOPELOGGER_SRC_LOG_SETTINGS_H_

// Which channels to log.
enum class ChannelChoice { kChannel1, kChannel2, kBoth };

// Where the readings go.
enum class OutputChoice { kScreen, kCsv, kBoth };

// The user's choices for one logging run.
struct LogSettings {
	ChannelChoice channels = ChannelChoice::kBoth;
	OutputChoice output = OutputChoice::kBoth;
	int logging_seconds = 60;
	int seconds_between_readings = 5;
};

#endif  // SCOPELOGGER_SRC_LOG_SETTINGS_H_
