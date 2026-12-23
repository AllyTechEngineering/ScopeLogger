#ifndef SCOPELOGGER_SRC_VOLTAGE_CONVERTER_H_
#define SCOPELOGGER_SRC_VOLTAGE_CONVERTER_H_

#include "src/capture.h"
#include "src/scope_settings.h"

// Turns raw scope samples into volts.
class VoltageConverter {
public:
	// probe_factor is 1 for a 1X probe and 10 for a 10X probe.
	explicit VoltageConverter(double probe_factor);

	double ToVolts(short raw, const ScopeSettings& settings) const;
	double AverageVolts(const Capture& capture) const;

private:
	double probe_factor_;
};

#endif  // SCOPELOGGER_SRC_VOLTAGE_CONVERTER_H_
