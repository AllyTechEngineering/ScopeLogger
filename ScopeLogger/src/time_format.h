#ifndef SCOPELOGGER_SRC_TIME_FORMAT_H_
#define SCOPELOGGER_SRC_TIME_FORMAT_H_

#include <chrono>
#include <string>

// Returns local time as text, such as "2026-12-23 15:36:03".
std::string FormatLocalTime(std::chrono::system_clock::time_point time);

// Returns local time for a file name, such as "2026-12-23_153603".
std::string FormatFileTime(std::chrono::system_clock::time_point time);

#endif  // SCOPELOGGER_SRC_TIME_FORMAT_H_