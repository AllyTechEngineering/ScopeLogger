#ifndef SCOPELOGGER_SRC_CHANNEL_H_
#define SCOPELOGGER_SRC_CHANNEL_H_

#include <vector>

// One input on the scope, with its own settings.
class Channel {
public:
	Channel(int number, int volt_div, double probe_factor);

	int number() const;
	int volt_div() const;

	double ToVolts(short raw) const;
	double AverageVolts(const std::vector<short>& samples) const;

private:
	int number_;           // 1 or 2
	int volt_div_;         // Hantek's setting number: 6 means 2 V per division
	double probe_factor_;  // 1 for a 1X probe, 10 for 10X
};

#endif  // SCOPELOGGER_SRC_CHANNEL_H_
