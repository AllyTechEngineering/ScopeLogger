#ifndef SCOPELOGGER_SRC_READING_H_
#define SCOPELOGGER_SRC_READING_H_

#include <chrono>

// One line in the log.
struct Reading {
	std::chrono::system_clock::time_point time;
	double seconds_since_start = 0.0;
	int channel = 0;
	double volts = 0.0;
};

#endif  // SCOPELOGGER_SRC_READING_H_
