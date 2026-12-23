#include "src/csv_logger.h"

#include <format>
#include <fstream>
#include <string>

#include "src/report_error.h"
#include "src/time_format.h"

CsvLogger::CsvLogger(const std::string& file_name) : file_(file_name) {
    if (!file_) {
        throw ReportError("Could not create " + file_name);
    }
    file_ << "time,seconds,channel,volts\n";
}

void CsvLogger::Write(const Reading& reading) {
    file_ << std::format("{},{:.1f},{},{:.2f}\n", FormatLocalTime(reading.time),
        reading.seconds_since_start, reading.channel,
        reading.volts);
    file_.flush();
    if (!file_) {
        throw ReportError("Could not write to the CSV file");
    }
}