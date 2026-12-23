#ifndef SCOPELOGGER_SRC_CAPTURE_H_
#define SCOPELOGGER_SRC_CAPTURE_H_

#include <vector>

// Raw samples from both channels, taken at the same time.
struct Capture {
	std::vector<short> channel_1;
	std::vector<short> channel_2;
};

#endif  // SCOPELOGGER_SRC_CAPTURE_H_
