#ifndef SCOPELOGGER_SRC_CONSOLE_LOGGER_H_
#define SCOPELOGGER_SRC_CONSOLE_LOGGER_H_

#include "src/logger.h"
#include "src/reading.h"

// Writes each reading to the screen.
class ConsoleLogger : public Logger {
public:
	void Write(const Reading& reading) override;
};

#endif  // SCOPELOGGER_SRC_CONSOLE_LOGGER_H_
