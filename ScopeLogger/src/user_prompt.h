#ifndef SCOPELOGGER_SRC_USER_PROMPT_H_
#define SCOPELOGGER_SRC_USER_PROMPT_H_

#include "src/log_settings.h"

// Asks the user what to log, and watches for the stop key.
class UserPrompt {
public:
	explicit UserPrompt(const LogSettings& last_settings);

	// Asks each question. Pressing Enter keeps the last setting.
	LogSettings AskForSettings() const;

	// Returns true if the user has pressed Q.
	bool StopRequested() const;

private:
	LogSettings last_settings_;
};

#endif  // SCOPELOGGER_SRC_USER_PROMPT_H_