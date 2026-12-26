# Software Requirements Specification: hc_scope_test

**Version:** 2.0
**Date:** 2026-12-26

## 1 Introduction

- **1.1 Purpose:** Log two 0 to 5 V DC voltage analog sensor signals using a Hantek 6022BE oscilloscope.
- **1.2 In scope:** A Windows console program, one scope, channels 1 and 2.
- **1.3 Out of scope:** Graphical display, other scope models, precision calibration.

### 1.4 Conventions

- Each requirement uses "shall" and can be checked by test, demonstration or inspection.
- Each section has a priority of High, Medium or Low. A requirement shows its own priority only where it differs from its section.
- Optional requirements use "shall" with a Low priority.
- Values marked † are proposed and will be confirmed after the first real measurements.

## 2 Overall description

- **2.1 User:** One person who can connect the probes and run a console program.
- **2.2 Test signals:** Two typical analog sensors, each with a 0 to 5 V DC output.
- **2.3 Constraint:** Hantek's library is 32-bit, so the program is built for x86.
- **2.4 Operating condition:** Both probes are set to 10X.

## 3 Scope connection

**Priority: High**

- **3.1** The system shall connect to the first Hantek 6022BE found.
- **3.2** When no scope is found, the system shall print "Hantek 6022BE not found" and exit.

## 4 Voltage reading

**Priority: High**

- **4.1** The system shall take one reading from each selected channel at the interval set by the user.
- **4.2** Each reading shall be the average of at least 1,000 samples.
- **4.3** The system shall convert each reading to volts.
- **4.4** From 0.5 V to 4.5 V, each reading shall be within ±0.25 V of a multimeter.
- **4.5** When a sample is at the limit of the scope's range, the system shall mark the reading "OVER RANGE". *(Priority: Low, not yet implemented)*
- **4.6** When a read fails, the system shall print "Could not read from the scope", stop logging and keep the readings already saved.

## 5 Logging

**Priority: High**

- **5.1** When screen output is selected, the system shall print each reading's date, time, seconds since the start, channel and voltage.
- **5.2** When CSV output is selected, the system shall save the same values as one row in a CSV file.
- **5.3** The system shall show voltages with two decimal places. *(Priority: Medium)*
- **5.4** When the CSV file cannot be created, the system shall print an error and exit.
- **5.5** The system shall stop logging and close the file when the logging time ends or the user presses Q.
- **5.6** The system shall let the user select the channels, the output, the logging time and the time between readings.
- **5.7** When an answer is not a whole number in the allowed range, the system shall ask again.
- **5.8** The system shall create a new CSV file for each run, named with the date and time.
- **5.9** The system shall save the user's selections and offer them as the defaults on the next run. *(Priority: Medium)*
- **5.10** When logging ends normally or by Q, the system shall print the number of readings logged.

## 6 Software design

**Priority: High**

- **6.1** Only the `Scope` class shall call Hantek's library.
- **6.2** The data members of every class shall be private. A `struct` that only carries values shall have public data members.
- **6.3** `ConsoleLogger` and `CsvLogger` shall inherit from an abstract `Logger` class.
- **6.4** `CsvLogger` shall open its file when it is created and close it when it is destroyed.
- **6.5** `DataLogger` shall use the scope by reference, and use loggers only through the `Logger` interface.
- **6.6** `Scope` shall contain two `Channel` objects, and each `Channel` shall convert its own samples to volts.
- **6.7** `ScopeError` and `ReportError` shall inherit from `std::runtime_error`.

## 7 Safety

**Priority: High**

- **7.1** The README shall state the scope's maximum input voltage.