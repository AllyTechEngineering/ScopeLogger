#ifndef SCOPELOGGER_SRC_SCOPE_SETTINGS_H_
#define SCOPELOGGER_SRC_SCOPE_SETTINGS_H_

// How to take samples
struct ScopeSettings {
	int volt_div = 5;          // 1 V per division
	int time_div = 14;         // 1 million samples per second
	int sample_count = 10240;  // about 10 ms of signal
};

#endif  // SCOPELOGGER_SRC_SCOPE_SETTINGS_H_
