#ifndef SCOPELOGGER_SRC_SETTINGS_FILE_H_
#define SCOPELOGGER_SRC_SETTINGS_FILE_H_

#include <string>

#include "src/log_settings.h"

// Remembers the user's choices between runs.
class SettingsFile {
public:
	explicit SettingsFile(const std::string& file_name);

	// Returns the saved settings, or the defaults if there are none.
	LogSettings Load() const;

	// Returns false if the file can't be written.
	bool Save(const LogSettings& settings) const;

private:
	std::string file_name_;
};

#endif  // SCOPELOGGER_SRC_SETTINGS_FILE_H_
