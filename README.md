# hc_scope_test

C++ tools for the **Hantek 6022BE** USB oscilloscope, built on Hantek's own SDK (`HTMarch.dll`).

This is a small project that shows the standard way to work with a vendor instrument DLL: a C header, an import library and a 32-bit DLL, called from a native C++ console app in Visual Studio.

## Status

| Feature | Status |
|---|---|
| Connect to the scope (`dsoOpenDevice`) | ✅ Working |
| Zero-offset calibration (`dsoCalibrate` / `dsoSetCalLevel`) | Planned |
| Probe compensation checker (overshoot on the CAL square wave) | Planned |
| Peak-to-peak pass/fail test on the CAL signal | Planned |

## Hardware

- Hantek 6022BE (2 channels, 20 MHz, 8-bit, up to 48 MSa/s)
- The scope's built-in **CAL** output (about 1 kHz, 2 V peak-to-peak square wave), used as the test signal. No signal generator needed.

## Requirements

- Windows 10 or 11 (64-bit is fine)
- Visual Studio Community 2026 with the **Desktop development with C++** workload
- **Microsoft Visual C++ 2010 SP1 Redistributable (x86)**, because `HTMarch.dll` depends on `MSVCR100.dll`
  https://www.microsoft.com/download/details.aspx?id=26999 (choose `vcredist_x86.exe`)
- Hantek 6022BE driver and SDK from https://www.hantek.com (Download → PC USB Oscilloscope → 6022BE)

## Setup

### 1. Get the Hantek SDK files

Hantek's files are **not included** in this repository. From the Hantek SDK download (`HT6022_SDK`), copy:

| File | SDK folder | Copy to |
|---|---|---|
| `HTMarch.h` | `Header` | `hc_scope_test\` (next to `hc_scope_test.cpp`) |
| `HTMarch.lib` | `Hantek6022BE` | `hc_scope_test\` (next to `hc_scope_test.cpp`) |
| `HTMarch.dll` | `Hantek6022BE` | `Debug\` (next to `hc_scope_test.exe`) |

### 2. Fix Hantek's header (one space)

`HTMarch.h` was written for VC++ 6.0. On line 10, modern C++ compilers read `"C"__declspec` as a user-defined string literal, which causes about 28 errors (C3690, C2144, C4430).

Change line 10 from:

```cpp
#define HTMARCH_API extern "C"__declspec(dllimport)
```

to:

```cpp
#define HTMARCH_API extern "C" __declspec(dllimport)
```

### 3. Build as x86

`HTMarch.dll` is 32-bit, so the project **must** be built for **x86** (Win32). An x64 build can't load it.

The library is linked in code:

```cpp
#include <windows.h>
#include "HTMarch.h"
#pragma comment(lib, "HTMarch.lib")
```

## Run

1. Plug in the scope.
2. **Close Hantek's own scope software.** Only one program can use the scope at a time.
3. In Visual Studio, select **x86** and press **Ctrl+F5**.

Expected output:

```
Connected to Hantek 6022BE
```

## Troubleshooting

| Problem | Cause | Fix |
|---|---|---|
| ~28 build errors in `HTMarch.h` | Missing space after `"C"` on line 10 | See Setup step 2 |
| `MSVCR100.dll was not found` | VC++ 2010 runtime missing | Install the **x86** VC++ 2010 SP1 Redistributable |
| `HTMarch.dll was not found` | DLL not next to the .exe | Copy `HTMarch.dll` into the `Debug` folder |
| `Not connected` | Hantek's app is open, or the scope is unplugged | Close Hantek's app and check the USB cable |
| Windows says "A driver can't load on this device" | Windows **Memory Integrity** (Core isolation) blocks Hantek's older driver | Turning Memory Integrity off lets the driver load, but lowers system protection. Turn it back on when you're done. |

## SDK quick reference

From Hantek's SDK manual (`SDK_VB6_0__HTMarch_dll-EN.pdf`):

| Function | Purpose |
|---|---|
| `dsoOpenDevice(index)` | Returns 1 if the scope is connected |
| `dsoGetCalLevel(index, cal, 32)` | Reads the 32-value calibration table (needed before reading data) |
| `dsoSetVoltDIV(index, ch, code)` | Volts/div: 0=20mV, 1=50mV, 2=100mV, 3=200mV, 4=500mV, 5=1V, 6=2V, 7=5V |
| `dsoSetTimeDIV(index, code)` | Sample rate: 0–10=48MSa/s, 11=16M, 12=8M, 13=4M, 14–24=1M, 25=500k, 26=200k, 27=100k |
| `dsoReadHardData(...)` | Captures raw samples from CH1 and CH2. Returns -1 on failure. |
| `dsoCalibrate(...)` / `dsoSetCalLevel(...)` | Measures and stores zero-offset calibration |

Note: the manual doesn't say how to convert raw sample values to volts. This project works that out by measuring the known CAL signal.

## License

This project's code is released under the [MIT License](LICENSE).

Hantek's SDK files (`HTMarch.h`, `HTMarch.lib`, `HTMarch.dll`) are not part of this repository and are not covered by this license. Download them from https://www.hantek.com.

## Author

Bob Taylor
