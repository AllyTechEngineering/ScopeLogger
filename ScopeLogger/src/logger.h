#ifndef SCOPELOGGER_SRC_LOGGER_H_
#define SCOPELOGGER_SRC_LOGGER_H_

#include "src/reading.h"

// The parent of every report. Each child decides how to write a reading.
class Logger {
public:
	virtual ~Logger() = default;

	virtual void Write(const Reading& reading) = 0;
};

#endif  // SCOPELOGGER_SRC_LOGGER_H_
