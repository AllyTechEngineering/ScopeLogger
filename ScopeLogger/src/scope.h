#ifndef SCOPELOGGER_SRC_SCOPE_H_
#define SCOPELOGGER_SRC_SCOPE_H_

#include "src/capture.h"
#include "src/scope_settings.h"

// Talks to the Hantek 6022BE.
class Scope {
public:
	Scope();

	// Takes one capture from channel 1.
	Capture ReadSamples(const ScopeSettings& settings);

private:
	short cal_levels_[32];
};

#endif  // SCOPELOGGER_SRC_SCOPE_H_