#ifndef SCOPELOGGER_SRC_SCOPE_H_
#define SCOPELOGGER_SRC_SCOPE_H_

#include <array>

#include "src/capture.h"
#include "src/channel.h"

// Talks to the Hantek 6022BE.
class Scope {
public:
	// Connects to the scope. Throws ScopeError if it can't.
	Scope(const Channel& channel_1, const Channel& channel_2);

	// One object per instrument, so no copies.
	Scope(const Scope&) = delete;
	Scope& operator=(const Scope&) = delete;

	const Channel& channel_1() const;
	const Channel& channel_2() const;

	// Takes one burst of samples from both channels.
	Capture TakeSamples();

private:
	Channel channel_1_;
	Channel channel_2_;
	int time_div_ = 14;  // 1 MSa/s. See HARDWARE.md, section 4.
	std::array<short, 32> cal_levels_ = {};
};

#endif  // SCOPELOGGER_SRC_SCOPE_H_