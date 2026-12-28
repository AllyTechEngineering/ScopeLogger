# ScopeLogger

A C++20 console program that turns a Hantek 6022BE USB oscilloscope into a two-channel data logger for typical analog output sensors, 0-5 VDC range.

## Status

Version 1 is complete and tested with a Hantek 6022BE. See [REQUIREMENTS.md](REQUIREMENTS.md) for the full specification and [HARDWARE.md](HARDWARE.md) for the scope settings and where each value comes from.

| Feature | Requirements | Status |
|---|---|---|
| Connect to the scope | Section 3 | Done |
| Read voltage from channel 1, channel 2 or both | Section 4 | Done |
| Log to the screen, a CSV file or both | Section 5 | Done |
| Remember the user's settings | Section 5 | Done |
| Mark readings that are over range | Section 4 | Planned |

## Design

### Classes

| Class | Responsibility |
|---|---|
| `Scope` | Connects to the scope, takes samples, and is the only class that calls Hantek's library |
| `Channel` | Holds one channel's settings and converts its samples to volts |
| `Logger` | Abstract base class for anything that writes a reading |
| `ConsoleLogger` | Prints readings to the screen |
| `CsvLogger` | Saves readings to a CSV file |
| `UserPrompt` | Asks for the settings and checks for the stop key |
| `SettingsFile` | Saves and loads the user's settings |
| `DataLogger` | Runs one logging session |
| `ScopeError` | Exception for a scope that can't connect or be read |
| `ReportError` | Exception for a CSV file that can't be created or written |

### Data types

| Type | What it holds |
|---|---|
| `Capture` | Raw samples from both channels |
| `Reading` | One time, channel and voltage |
| `LogSettings` | The user's choices for a run |

## What you need

- Windows 10 or 11 (64-bit)
- Visual Studio Community with the "Desktop development with C++" workload
- Hantek 6022BE with its driver and SDK
- [Microsoft Visual C++ 2010 SP1 Redistributable](https://www.microsoft.com/download/details.aspx?id=26999). 
- Download and install `vcredist_x86.exe`. Hantek's software needs it to run.
- Two probes with a 10X setting

## Build

1. Copy `HTMarch.h`, `HTMarch.lib` and `HTMarch.dll` from Hantek's SDK into `ScopeLogger/hantek/`. They are not in this repository because they belong to Hantek.
2. In `HTMarch.h`, line 10, add a space after `"C"` so the line reads: `#define HTMARCH_API extern "C" __declspec(dllimport)`
3. Open the solution in Visual Studio.
4. Select **x86** in the toolbar, because Hantek's library is 32-bit.
5. Press **Ctrl+Shift+B**.

## Run

1. Set both probes to **10X** and connect them to the signals.
2. Press **Ctrl+F5** and answer the four questions. Press Enter to keep the value in `[ ]`.
3. Press **Q** to stop early.

Example output:

```
2026-12-26 10:13:30  0.0 s  CH1  1.02 V
2026-12-26 10:13:30  0.0 s  CH2  4.24 V
```

Each run with CSV output creates a new file named with the date and time, such as `2026-12-26_101330.csv`.

## Troubleshooting

| Problem | Fix |
|---|---|
| Windows says `MSVCR100.dll` was not found | Install the Visual C++ 2010 SP1 Redistributable listed under "What you need" |
| About 28 build errors in `HTMarch.h` | Add the space described in Build step 2 |
| `Hantek 6022BE not found` | Check the USB cable, and close Hantek's own software |
| Voltages read 10 times too high | Set both probes to 10X |

## Safety

The scope's maximum input is ±5 V. Its inputs are protected to 35 V peak. Never connect it to mains voltage.

## Author

Bob Taylor