# ScopeLogger

A C++20 console program that turns a Hantek 6022BE USB oscilloscope into a two-channel data logger for 0 to 5 V DC analog signals.

## Why I built it

I am developing a proofing oven and needed design validation data. During bench testing, I need to log the amplified outputs of two different thermistor (NTC) temperature-sensing circuits at the same time. ScopeLogger uses an oscilloscope I already own to do that.

## Status

See [REQUIREMENTS.md](REQUIREMENTS.md) for the full specification.

| Feature | Status |
|---|---|
| Connect to the scope | Done |
| Read voltage from channels 1 and 2 | Done |
| Log to the screen, a CSV file, or both | Done |
| Choose channels, output, logging time, and interval | Done |
| Remember the last settings | Done |
| Check readings against a multimeter | Done |
| Mark over-range readings | Planned |

## What you need

- Windows 10 or 11 (64-bit)
- Hantek 6022BE with both probes set to 10X
- [Visual Studio Community](https://visualstudio.microsoft.com/vs/community/) with the "Desktop development with C++" workload
- [Hantek 6022BE driver](https://www.hantek.com/Products/SoftwareDL?id=45924)
- [Hantek 6022BE SDK](https://www.hantek.com/Product/Hantek6000/HT6022_SDK.zip)
- [Microsoft Visual C++ 2010 SP1 Redistributable](https://www.microsoft.com/download/details.aspx?id=26999), x86 version

See [HARDWARE.md](HARDWARE.md) for the scope's limits and settings.

## Setup

### 1. Install the driver

The Hantek driver does not work with Memory Integrity, a Windows security setting. You cannot use the scope with it on.

1. Open Windows Security > Device security > Core isolation details.
2. Turn Memory Integrity off and restart.
3. Install the Hantek driver and plug in the scope.

Windows will not let you turn Memory Integrity back on while the Hantek driver is installed. When you are finished with the scope, remove the driver:

1. Unplug the scope and open Device Manager.
2. Click **View** > **Show hidden devices**, then find the Hantek6022BE USB driver.
3. Right-click it, click **Properties**, and click the **Driver** tab.
4. Click **Uninstall Device**.
5. Check **Attempt to remove the driver for this device**, then click **Uninstall**.
6. Restart and turn Memory Integrity on.

Reinstall the driver when you want to use the scope again.

### 2. Add the Hantek SDK files

They are not included in this repository. Copy these from the SDK into `ScopeLogger/hantek`:

| File | SDK folder |
|---|---|
| `HTMarch.h` | `Header` |
| `HTMarch.lib` | `Hantek6022BE` |
| `HTMarch.dll` | `Hantek6022BE` |

### 3. Fix one line in HTMarch.h

Modern C++ needs a space that is missing on line 10. Without it, the build fails with about 28 errors.

Change:

```cpp
#define HTMARCH_API extern "C"__declspec(dllimport)
```

To:

```cpp
#define HTMARCH_API extern "C" __declspec(dllimport)
```

### 4. Install the Visual C++ 2010 runtime

Choose `vcredist_x86.exe`, even on 64-bit Windows. Hantek's library needs `MSVCR100.dll` from it.

## Build and run

1. Close Hantek's own software. Only one program can use the scope at a time.
2. Open `ScopeLogger.slnx` in Visual Studio.
3. Select **x86** in the toolbar, because Hantek's library is 32-bit.
4. Press **Ctrl+F5**.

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

## Safety

The scope's maximum input is ±5 V. Its inputs are protected to 35 V peak. Never connect it to mains voltage.

## Author

Bob Taylor