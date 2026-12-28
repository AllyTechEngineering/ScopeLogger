# ScopeLogger

A C++20 console program that turns a Hantek 6022BE USB oscilloscope into a two-channel data logger for 0 to 5 V DC analog signals.

## Why I built it

I am developing a proofing oven and needed design validation data. During bench testing, I need to log the amplified outputs of two different thermistor (NTC) temperature-sensing circuits at the same time. ScopeLogger uses an oscilloscope I already own to do that.

## Status

See [REQUIREMENTS.md](REQUIREMENTS.md) for the full specification.

| Feature | Requirements | Status |
|---|---|---|
| Connect to the scope | Section 3 | Done |
| Read voltage from channels 1 and 2 | Section 4 | Done |
| Log to the screen, a CSV file, or both | Section 5 | Done |
| Choose channels, output, logging time, and interval | Section 5 | Done |
| Remember the last settings | Section 5 | Done |
| Check accuracy against a multimeter | 4.4 | To do |
| Mark over-range readings | 4.5 | Planned |

## How it works

1. The program connects to the scope and asks what to log.
2. At each interval, it takes 10,240 samples per channel and averages them into one reading.
3. It converts each reading to volts and sends it to the screen, a CSV file, or both.
4. It stops when the time is up or when the user presses Q.

## Design

| Class | Responsibility |
|---|---|
| `Scope` | Connects to the scope and is the only class that calls Hantek's library |
| `Channel` | Holds one input's settings and converts its samples to volts |
| `Reading` | Holds one time, channel, and voltage |
| `Logger` | Interface for anything that can log a reading |
| `ConsoleLogger` | Prints readings to the screen |
| `CsvLogger` | Saves readings to a CSV file |
| `DataLogger` | Takes timed readings and passes them to the loggers |
| `UserPrompt` | Asks for the settings and watches for the stop key |
| `SettingsFile` | Saves and loads the user's settings |

## Requirements

- Windows 10 or 11 (64-bit)
- Visual Studio Community with the "Desktop development with C++" workload
- Hantek 6022BE with its driver and SDK
- Both probes set to 10X
- See [HARDWARE.md](HARDWARE.md) for the scope's limits and settings.

## Build and run

1. Copy the Hantek SDK files, including `HTMarch.h` and `HTMarch.dll`, into `ScopeLogger/hantek`. They are not included in this repository.
2. Open the solution in Visual Studio.
3. Select **x86** in the toolbar, because Hantek's library is 32-bit.
4. Press **Ctrl+F5**.

## Safety

The scope's maximum input is ±5 V. Its inputs are protected to 35 V peak. Never connect it to mains voltage.

## Author

Bob Taylor