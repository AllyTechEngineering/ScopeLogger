#ifndef SCOPELOGGER_SRC_CSV_LOGGER_H_
#define SCOPELOGGER_SRC_CSV_LOGGER_H_

#include <fstream>
#include <string>

#include "src/logger.h"
#include "src/reading.h"

// Writes each reading as one row in a CSV file.
class CsvLogger : public Logger {
public:
	// Creates the file. Throws ReportError if it can't.
	explicit CsvLogger(const std::string& file_name);

	void Write(const Reading& reading) override;

private:
	std::ofstream file_;
};

#endif  // SCOPELOGGER_SRC_CSV_LOGGER_H_
