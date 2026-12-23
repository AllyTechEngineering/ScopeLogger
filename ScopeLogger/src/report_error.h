#ifndef SCOPELOGGER_SRC_REPORT_ERROR_H_
#define SCOPELOGGER_SRC_REPORT_ERROR_H_

#include <stdexcept>
#include <string>

// Thrown when a report can't be opened or written.
class ReportError : public std::runtime_error {
public:
    explicit ReportError(const std::string& message)
        : std::runtime_error(message) {}
};

#endif  // SCOPELOGGER_SRC_REPORT_ERROR_H_
