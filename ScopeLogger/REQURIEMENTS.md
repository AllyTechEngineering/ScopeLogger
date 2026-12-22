# Software Requirements Specification: hc_scope_test

**Version:** 1.0
**Date:** 2026-12-22

## 1 Introduction

- **1.1 Purpose:** Log a slow 0 to 5 V DC voltage using a Hantek 6022BE oscilloscope and a C++ program with a clear object-oriented design.
- **1.2 In scope:** A Windows console program, one scope, channel 1.
- **1.3 Out of scope:** Graphical display, other scope models, precision calibration.

### 1.4 Conventions

- Each requirement uses "shall" and can be checked by test, demonstration or inspection.
- Each section has a priority of High, Medium or Low. A requirement shows its own priority only where it differs from its section.
- Optional requirements use "shall" with a Low priority.
- Values marked † are proposed and will be confirmed after the first real measurements.

## 2 Overall description

- **2.1 User:** One person who can connect a probe and run a console program.
- **2.2 UUT signal shall be a 0 to 5VDC and is the analog output of a temperature sensor circuit.
- **2.3 Constraint:** Hantek's library is 32-bit, so the program is built for x86.

## 3 Scope connection

**Priority: High**

- **3.1** The system shall connect to the first Hantek 6022BE found.
- **3.2** When no scope is found, the system shall print "Hantek 6022BE not found" and exit.

## 4 Voltage reading

**Priority: High**

- **4.1** The system shall take one reading from channel 1 every 1 second†.
- **4.2** Each reading shall be the average of at least 1,000† samples.
- **4.3** The system shall convert each reading to volts.
- **4.4** From 0.5 V to 4.5 V, each reading shall be within ±0.25 V† of a multimeter.
- **4.5** When a sample is at the limit of the scope's range, the system shall mark the reading "OVER RANGE". *(Priority: Medium)*
- **4.6** When a read fails, the system shall print an error and log no voltage for that reading.

## 5 Logging

**Priority: High**

- **5.1** The system shall print each reading's time and voltage to the console.
- **5.2** The system shall save each reading's date, time and voltage as one row in a CSV file.
- **5.3** The system shall show voltages with two decimal places. *(Priority: Medium)*
- **5.4** When the CSV file cannot be opened, the system shall print an error and exit.
- **5.5** The system shall stop logging and close the file when the user presses a key.
- **5.6** The system shall let the user set the time between readings. *(Priority: Low)*

## 6 Software design

**Priority: High**

- **6.1** Only the `Scope` class shall call Hantek's library.
- **6.2** The data members of every class shall be private.
- **6.3** `ConsoleLogger` and `CsvLogger` shall derive from an abstract `Logger` class.
- **6.4** `CsvLogger` shall open its file in its constructor and close it in its destructor.
- **6.5** `DataLogger` shall contain the scope and use loggers only through the `Logger` interface.

## 7 Safety

**Priority: High**

- **7.1** The README shall state the scope's maximum input voltage.