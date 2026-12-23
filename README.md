# ScopeLogger

A C++20 console program that turns a Hantek 6022BE USB oscilloscope into a simple data logger for 0 to 5 V DC temperature analog signals.

## Status

In development. See [REQUIREMENTS.md](REQUIREMENTS.md) for the full specification.

| Feature | Requirements | Status |
|---|---|---|
| Connect to the scope | Section 3 | Planned |
| Read voltage from channel 1 | Section 4 | Planned |
| Log to the console and a CSV file | Section 5 | Planned |

## Design

| Class | Responsibility |
|---|---|
| `Reading` | Holds one time and voltage |
| `Scope` | Connects to the scope and is the only class that calls Hantek's library |
| `Logger` | Interface for anything that can log a reading |
| `ConsoleLogger` | Prints readings to the console |
| `CsvLogger` | Saves readings to a CSV file |
| `DataLogger` | Takes readings and passes them to the loggers |

## Requirements

- Windows 10 or 11 (64-bit)
- Visual Studio Community with the "Desktop development with C++" workload
- Hantek 6022BE with its driver and SDK
- See [HARDWARE.md](HARDWARE.md) for the scope's limits and settings.

## Build and run

1. Open the solution in Visual Studio.
2. Select **x86** in the toolbar, because Hantek's library is 32-bit.
3. Press **Ctrl+F5**.

## Safety

The scope's maximum input is ±5 V. Its inputs are protected to 35 V peak. Never connect it to mains voltage.

## Author

Bob Taylor