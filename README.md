# hc_scope_test

A C++20 console program that connects to a **Hantek 6022BE** USB oscilloscope through the vendor's SDK. The goal is an automated check of the scope and its probes, using the scope's own CAL signal.

![C++20](https://img.shields.io/badge/C%2B%2B-20-blue)
![Platform: Windows x86](https://img.shields.io/badge/platform-Windows%20x86-lightgrey)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

## Contents

- [Status](#status)
- [How it works](#how-it-works)
- [Requirements](#requirements)
- [Getting started](#getting-started)
- [Safety](#safety)
- [Project structure](#project-structure)
- [Testing](#testing)
- [Troubleshooting](#troubleshooting)
- [SDK quick reference](#sdk-quick-reference)
- [Contributing](#contributing)
- [License](#license)

## Status

Early development. Today the program connects to the scope and reports whether it was found. The full specification is in [REQUIREMENTS.md](REQUIREMENTS.md).

| Feature | Requirements | Status |
|---|---|---|
| Connect to the scope | [Section 4](REQUIREMENTS.md#4-scope-connection) | Working; error check on calibration levels to be added |
| Capture samples from CH1 and CH2 | [Section 5](REQUIREMENTS.md#5-signal-acquisition) | Planned |
| Convert samples to volts | [Section 6](REQUIREMENTS.md#6-voltage-conversion) | Planned |
| Peak-to-peak pass/fail test | [Section 7](REQUIREMENTS.md#7-peak-to-peak-test) | Planned |
| Zero-offset calibration | [Section 8](REQUIREMENTS.md#8-zero-offset-calibration) | Planned |
| Probe compensation check | [Section 9](REQUIREMENTS.md#9-probe-compensation-check) | Planned |

## How it works

```mermaid
flowchart LR
    Main["main()"] --> Scope["Scope class"]
    Scope -- "C function calls" --> DLL["HTMarch.dll"]
    DLL -- "USB driver" --> HW["Hantek 6022BE"]
```

Hantek supplies a C interface: a header, an import library and a 32-bit DLL. The `Scope` class wraps it:

- The constructor opens the device and reads its calibration levels. If the scope is not found, it throws `std::runtime_error`.
- Copying is disabled, because one object represents one physical scope.

## Requirements

**Hardware**

- Hantek 6022BE (2 channels, 20 MHz bandwidth, 8-bit, up to 48 MSa/s)
- A probe, for the planned measurements. The scope's CAL output (about 1 kHz, 2 V peak-to-peak) is the test signal, so no signal generator is needed.

**Software**

- 64-bit Windows 10 or 11
- Visual Studio Community 2026 with the **Desktop development with C++** workload
- Hantek 6022BE driver and SDK, from [hantek.com](https://www.hantek.com) (Download → PC USB Oscilloscope → 6022BE)
- [Microsoft Visual C++ 2010 SP1 Redistributable](https://www.microsoft.com/download/details.aspx?id=26999), the **x86** version (`vcredist_x86.exe`), because `HTMarch.dll` depends on `MSVCR100.dll`

## Getting started

1. **Clone the repository.**

   ```
   git clone https://github.com/AllyTechEngineering/hc_scope_test.git
   ```

2. **Open `hc_scope_test.slnx`** in Visual Studio.
3. **Select x86** in the toolbar. `HTMarch.dll` is 32-bit, so an x64 build cannot use it.
4. **Build** with **Ctrl+Shift+B**. This creates the `Debug` folder beside the solution file.
5. **Copy `HTMarch.dll`** from the `Hantek6022BE` folder of the SDK into that `Debug` folder, next to `hc_scope_test.exe`. The DLL is not in this repository.
6. **Plug in the scope** and close Hantek's own software. Only one program can use the scope at a time.
7. **Run** with **Ctrl+F5**.

Expected output:

```
Connected to Hantek 6022BE
```

If the scope is not found:

```
Error: Hantek 6022BE not found
```

### Using a fresh copy of Hantek's header

The `HTMarch.h` in this repository already has one correction. Hantek's original was written for Visual C++ 6.0, and modern compilers read `"C"__declspec` as a user-defined string literal, which causes about 28 errors (C3690, C2144, C4430). If you replace the file, add the missing space on line 10:

```cpp
#define HTMARCH_API extern "C" __declspec(dllimport)
```

## Safety

The 6022BE accepts a maximum input of **±5 V**, and its inputs are protected to **35 V peak** without external attenuation, according to [Hantek's manual](https://akizukidenshi.com/goodsaffix/Hantek6022BE_Manual_EN.pdf). Do not connect it to mains voltage.

## Project structure

```
hc_scope_test/
├── README.md
├── REQUIREMENTS.md            Software requirements specification
├── LICENSE
├── hc_scope_test.slnx         Visual Studio solution
└── hc_scope_test/
    ├── hc_scope_test.cpp      Program entry point
    ├── Scope.h, Scope.cpp     Wrapper class for the scope
    ├── ScopeTypes.h           Settings and capture data types
    ├── HTMarch.h              Hantek SDK header (with the correction above)
    ├── HTMarch.lib            Hantek SDK import library
    └── hc_scope_test.vcxproj  Visual Studio project
```

## Testing

There are no automated tests yet. The plan is in [section 12 of the requirements](REQUIREMENTS.md#12-verification-and-traceability): calculations are tested without a scope, and each test names the requirement it checks.

## Troubleshooting

| Problem | Cause | Fix |
|---|---|---|
| About 28 build errors in `HTMarch.h` | The header was replaced with Hantek's original | [Add the missing space](#using-a-fresh-copy-of-hanteks-header) |
| Unresolved external symbols such as `dsoOpenDevice` | The build is x64 | Select **x86** and rebuild |
| `HTMarch.dll was not found` | The DLL is not next to the program | Copy `HTMarch.dll` into the `Debug` folder |
| `MSVCR100.dll was not found` | The Visual C++ 2010 runtime is missing | Install the **x86** redistributable |
| `Hantek 6022BE not found` | Hantek's software is open, or the scope is unplugged | Close Hantek's software and check the USB cable |
| Windows says "A driver can't load on this device" | Windows **Memory Integrity** (Core isolation) blocks Hantek's older driver | Turning Memory Integrity off lets the driver load but lowers system protection. Turn it back on when you finish. |

## SDK quick reference

From Hantek's SDK manual (`SDK_VB6_0__HTMarch_dll-EN.pdf`):

| Function | Purpose |
|---|---|
| `dsoOpenDevice(index)` | Returns 1 if the scope is connected |
| `dsoGetCalLevel(index, cal, 32)` | Reads the 32 calibration levels, needed before reading data |
| `dsoSetVoltDIV(index, ch, code)` | Volts/div: 0 = 20 mV, 1 = 50 mV, 2 = 100 mV, 3 = 200 mV, 4 = 500 mV, 5 = 1 V, 6 = 2 V, 7 = 5 V |
| `dsoSetTimeDIV(index, code)` | Sample rate: 0–10 = 48 MSa/s, 11 = 16 MSa/s, 12 = 8 MSa/s, 13 = 4 MSa/s, 14–24 = 1 MSa/s, 25 = 500 kSa/s, 26 = 200 kSa/s, 27 = 100 kSa/s |
| `dsoReadHardData(...)` | Captures raw samples from CH1 and CH2. Returns -1 on failure. |
| `dsoCalibrate(...)`, `dsoSetCalLevel(...)` | Measure and store the zero-offset calibration |

The manual does not say how to convert raw samples to volts. See [section 6 of the requirements](REQUIREMENTS.md#6-voltage-conversion).

## Contributing

Issues and pull requests are welcome. Name the requirement IDs that a change affects, and update [REQUIREMENTS.md](REQUIREMENTS.md) in the same pull request if the behavior changes.

## License

This project's own code is released under the [MIT License](LICENSE).

`HTMarch.h`, `HTMarch.lib` and `HTMarch.dll` belong to Hantek and are not covered by that license.

## Author

Bob Taylor
