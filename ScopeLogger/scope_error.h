#ifndef SCOPELOGGER_SRC_SCOPE_ERROR_H_
#define SCOPELOGGER_SRC_SCOPE_ERROR_H_

#include <stdexcept>
#include <string>

// Thrown when the scope can't connect or be read.
class ScopeError : public std::runtime_error {
public:
    explicit ScopeError(const std::string& message)
        : std::runtime_error(message) {}
};

#endif  // SCOPELOGGER_SRC_SCOPE_ERROR_H_
