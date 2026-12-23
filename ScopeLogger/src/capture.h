#ifndef SCOPELOGGER_SRC_CAPTURE_H_
#define SCOPELOGGER_SRC_CAPTURE_H_

#include <vector>

#include "src/scope_settings.h"

// Raw samples and the settings used to take them.

struct Capture {
	ScopeSettings settings;
	std::vector<short> samples;  // raw channel 1 values
};

#endif  // SCOPELOGGER_SRC_CAPTURE_H_
