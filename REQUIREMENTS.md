# Software Requirements Specification: hc_scope_test

| | |
|---|---|
| **Version** | 0.1 (draft for review) |
| **Date** | 2026-12-22 |
| **Author** | Bob Taylor |
| **Status** | Not yet approved. Section 13 lists the open items. |

## Contents

1. [Introduction](#1-introduction)
2. [Overall description](#2-overall-description)
3. [Core system requirements](#3-core-system-requirements)
4. [Scope connection](#4-scope-connection)
5. [Signal acquisition](#5-signal-acquisition)
6. [Voltage conversion](#6-voltage-conversion)
7. [Peak-to-peak test](#7-peak-to-peak-test)
8. [Zero-offset calibration](#8-zero-offset-calibration)
9. [Probe compensation check](#9-probe-compensation-check)
10. [Results and data files](#10-results-and-data-files)
11. [Hazards](#11-hazards)
12. [Verification and traceability](#12-verification-and-traceability)
13. [Open items](#13-open-items)
14. [Change management](#14-change-management)

## 1 Introduction

### 1.1 Purpose: mission statement

Give an engineer a small, repeatable way to check a Hantek 6022BE oscilloscope and its probes from a Windows PC, using the scope's own CAL signal and a program written in modern C++.

### 1.2 Scope

The system is a Windows console program. It connects to one Hantek 6022BE over USB through Hantek's `HTMarch.dll`, captures samples, converts them to volts, and reports whether the measured signal is within limits.

The system does not include:

- a graphical waveform display
- control of any other oscilloscope model
- a replacement for Hantek's USB driver or DLL
- traceable metrology calibration of the scope

### 1.3 Definitions, acronyms and abbreviations

| Term | Meaning |
|---|---|
| ADC code | The raw integer that the scope returns for one sample, before conversion to volts |
| Amplitude | The high level minus the low level of the square wave |
| CAL signal | The square wave on the scope's probe compensation output, about 1 kHz and 2 V peak-to-peak |
| Calibration levels | The 32 zero-offset values that the scope stores and the SDK reads and writes |
| Capture | One set of samples from CH1 and CH2, with the settings used to take it |
| Clipping | A sample at the lowest or highest ADC code, which means that the input exceeded the measuring range |
| Edge error | The difference between the level just after an edge and the settled level, as a percentage of amplitude (defined in 9.1.3) |
| Limit | A lower or upper bound that a measured value is compared with |
| Peak-to-peak | The highest voltage minus the lowest voltage in a capture |
| Scale factor | The number of volts represented by one ADC code at a given volts-per-division setting |
| SDK | Hantek's software development kit: `HTMarch.h`, `HTMarch.lib` and `HTMarch.dll` |
| The system | The `hc_scope_test` program |

### 1.4 References

1. Hantek 6022BE User Manual, https://akizukidenshi.com/goodsaffix/Hantek6022BE_Manual_EN.pdf (accessed 2026-12-22)
2. Hantek SDK manual, `SDK_VB6_0__HTMarch_dll-EN.pdf`, supplied with the Hantek SDK
3. P. A. Laplante, *Requirements Engineering for Software and Systems*, the source of this document's structure and wording rules
4. ISO/IEC/IEEE 29148, Systems and software engineering: Life cycle processes: Requirements engineering

### 1.5 Overview

Requirements are grouped by feature area. Each area has a priority of High, Medium or Low, and a requirement shows its own priority only where it differs from its area.

- **Wording.** Each requirement uses "shall" and states a result that can be checked. Optional requirements also use "shall", with a Low priority.
- **Numbering.** The number is the requirement's permanent ID. A deleted requirement's number is not reused.
- **Verification.** Each requirement names its method: **T** (test), **D** (demonstration with the scope), **I** (inspection of code or files).
- **Unconfirmed values.** A value marked † is proposed and is listed in section 13. **TBD** marks missing information.

## 2 Overall description

### 2.1 Product perspective

The system sits between the user and Hantek's DLL. Hantek's DLL and USB driver are outside the system boundary.

```mermaid
flowchart LR
    User([User]) -- "commands" --> App
    App -- "results, exit code" --> User
    subgraph Boundary["System boundary"]
        App["hc_scope_test.exe"]
    end
    App -- "C function calls" --> DLL["HTMarch.dll<br/>(Hantek, 32-bit)"]
    DLL --> Driver["Hantek USB driver"]
    Driver -- "USB" --> Scope["Hantek 6022BE"]
    Scope -- "CAL signal through probe" --> Scope
    App -- "CSV, saved levels" --> Files[("Local files")]
```

### 2.2 Product functions

1. Connect to the scope and report whether it was found.
2. Capture samples from CH1 and CH2.
3. Convert samples to volts.
4. Test the peak-to-peak voltage of the CAL signal against limits.
5. Measure and store the zero offset.
6. Check whether a probe is correctly compensated.
7. Report results in a form that a person and another program can read.

### 2.3 User characteristics

**TBD-1:** the users besides the author, and how critical the system is.

The current assumption is one user who can operate an oscilloscope, connect a probe and run a console program.

#### 2.3.1 Stakeholder profiles

| Stakeholder | Interests | Constraints |
|---|---|---|
| Author and developer | A working tool, and clear C++ that can be explained line by line | Works in Visual Studio Community on Windows |
| Other users | TBD-1 | TBD-1 |
| Readers of the public repository | Being able to understand, build and review the project | May not own a scope |
| Hantek (SDK supplier) | Its files are used under its own terms | The SDK is outside this project's control |

### 2.4 Constraints

These cannot be traded off.

- **2.4.1** `HTMarch.dll` is a 32-bit library, so the program is built for x86 (Win32).
- **2.4.2** The SDK is a C interface, and its header needs `<windows.h>` included first.
- **2.4.3** Only one program can use the scope at a time.
- **2.4.4** The SDK has no function that closes the device.
- **2.4.5** The scope has 8-bit resolution and a stated DC accuracy of ±3% at 200 mV/div to 5 V/div, and ±6% at 20 mV/div to 100 mV/div (reference 1).

### 2.5 Assumptions and dependencies

- **2.5.1** Hantek's USB driver and the Visual C++ 2010 SP1 x86 runtime are installed.
- **2.5.2** The CAL signal is about 1 kHz and 2 V peak-to-peak. The manual gives both as approximate.
- **2.5.3** The SDK returns ADC codes from 0 to 255. This is to be confirmed with a first capture (TBD-3).

## 3 Core system requirements

**Priority: High**

### 3.1 Platform and build

| ID | Requirement | Verify |
|---|---|---|
| 3.1.1 | The system shall run on 64-bit Windows 10 and 64-bit Windows 11. | D |
| 3.1.2 | The system shall build as an x86 program from the repository's Visual Studio solution with zero errors. | I |
| 3.1.3 | The system shall build with zero compiler warnings in the project's own source files at warning level 4 (`/W4`). *Priority: Medium* | I |
| 3.1.4 | The system shall compile as C++20. | I |

### 3.2 Structure

| ID | Requirement | Verify |
|---|---|---|
| 3.2.1 | The system shall restrict calls to `HTMarch.dll` functions to one class. | I |
| 3.2.2 | The measurement functions shall produce results from stored sample data with no scope connected. | T |

### 3.3 Command line

| ID | Requirement | Verify |
|---|---|---|
| 3.3.1 | The system shall let the user select one of these operations with a command-line argument: connection check, peak-to-peak test, zero-offset calibration, probe compensation check. | T |
| 3.3.2 | When started with an unknown argument, the system shall print the list of valid arguments. | T |
| 3.3.3 | The system shall return exit code 0 when the operation succeeds or its test passes. | T |
| 3.3.4 | The system shall return exit code 1 when a test completes and its result is FAIL. | T |
| 3.3.5 | The system shall return exit code 2 when an error prevents the operation from completing. | T |

### 3.4 Error handling

| ID | Requirement | Verify |
|---|---|---|
| 3.4.1 | When an SDK function reports failure, the system shall print a message that names the failed operation. | T |
| 3.4.2 | When an SDK function reports failure, the system shall end the operation without printing a PASS or FAIL result. | T |
| 3.4.3 | The system shall write error messages to the standard error stream. *Priority: Medium* | T |

### 3.5 Performance

**Priority: Medium**

| ID | Requirement | Verify |
|---|---|---|
| 3.5.1 | The system shall report whether the scope is connected within 5 s† of starting. | D |
| 3.5.2 | The system shall print the peak-to-peak test result within 5 s† of starting. | D |

### 3.6 Security

**Priority: Medium**

| ID | Requirement | Verify |
|---|---|---|
| 3.6.1 | The system shall run under a standard Windows user account, without administrator rights. | D |
| 3.6.2 | The system shall operate without opening a network connection. | I |
| 3.6.3 | The system shall load `HTMarch.dll` only from the folder that contains the program. *Priority: Low* | T |

## 4 Scope connection

**Priority: High**

| ID | Requirement | Verify |
|---|---|---|
| 4.1.1 | The system shall connect to the first Hantek 6022BE found (device index 0). | D |
| 4.1.2 | When the connection succeeds, the system shall print "Connected to Hantek 6022BE". | D |
| 4.1.3 | When no scope responds, the system shall print an error message that contains "Hantek 6022BE not found". | D |
| 4.1.4 | After connecting, the system shall read the 32 calibration levels from the scope before the first capture. | T |
| 4.1.5 | When reading the calibration levels fails, the system shall report an error as defined in 3.4. | T |

## 5 Signal acquisition

**Priority: High**

### 5.1 Settings

| ID | Requirement | Verify |
|---|---|---|
| 5.1.1 | The system shall set volts per division separately for CH1 and CH2 to one of: 20 mV, 50 mV, 100 mV, 200 mV, 500 mV, 1 V, 2 V, 5 V. | D |
| 5.1.2 | The system shall set the sample rate to one of: 48 MSa/s, 16 MSa/s, 8 MSa/s, 4 MSa/s, 1 MSa/s, 500 kSa/s, 200 kSa/s, 100 kSa/s. | D |
| 5.1.3 | The system shall reject a setting outside the values in 5.1.1 and 5.1.2 before calling the SDK. | T |
| 5.1.4 | The system shall use 1 V/div and 1 MSa/s when the user gives no settings. | T |

### 5.2 Capture

| ID | Requirement | Verify |
|---|---|---|
| 5.2.1 | The system shall capture CH1 and CH2 in one operation. | D |
| 5.2.2 | The system shall capture at least 10 000† samples per channel, which is 10 periods of the CAL signal at 1 MSa/s. | T |
| 5.2.3 | The system shall trigger on a rising edge of CH1 when the user gives no trigger settings. | D |
| 5.2.4 | The system shall store with each capture the settings used to take it. | T |
| 5.2.5 | When a capture contains clipping on the measured channel, the system shall report an error that names the channel. | T |

## 6 Voltage conversion

**Priority: High**

The SDK manual does not say how to convert ADC codes to volts, so the scale factor has to be found by measurement. If it were found from the CAL signal, testing that same signal in section 7 would prove nothing: the result would be correct by definition. Requirement 6.1.3 prevents this.

| ID | Requirement | Verify |
|---|---|---|
| 6.1.1 | The system shall convert ADC codes to volts with a separate scale factor for each volts-per-division setting that it uses. | T |
| 6.1.2 | The system shall multiply converted voltages by the probe attenuation, which is 1 or 10. | T |
| 6.1.3 | The scale factors shall be determined from a reference voltage other than the CAL signal (TBD-2). | I |
| 6.1.4 | At 1 V/div, the converted value of a DC reference between 1 V and 4 V shall be within ±5%† of the reference value. | D |

## 7 Peak-to-peak test

**Priority: High**

| ID | Requirement | Verify |
|---|---|---|
| 7.1.1 | The system shall calculate the peak-to-peak voltage of the capture on CH1. | T |
| 7.1.2 | The system shall report PASS when the peak-to-peak voltage is from 1.80 V† to 2.20 V†, limits included. | T |
| 7.1.3 | The system shall report FAIL when the peak-to-peak voltage is outside the limits in 7.1.2. | T |
| 7.1.4 | The system shall let the user replace the lower and upper limits. *Priority: Medium* | T |
| 7.1.5 | The system shall reject a lower limit that is greater than the upper limit. *Priority: Medium* | T |
| 7.1.6 | When the measured frequency is outside 900 Hz† to 1100 Hz†, the system shall report an error stating that the CAL signal was not found. *Priority: Medium* | T |

## 8 Zero-offset calibration

**Priority: Medium**

| ID | Requirement | Verify |
|---|---|---|
| 8.1.1 | Before calibrating, the system shall tell the user to disconnect the probes and to let the scope warm up for 20 minutes. | D |
| 8.1.2 | The system shall start calibration only after the user confirms. | T |
| 8.1.3 | The system shall save the existing 32 calibration levels to a file before writing new levels to the scope. | T |
| 8.1.4 | When saving the existing levels fails, the system shall leave the scope's stored levels unchanged. | T |
| 8.1.5 | The system shall write the measured calibration levels to the scope. | D |
| 8.1.6 | After calibration, the mean voltage with no signal connected shall be within ±0.10 V† of 0 V at 1 V/div on each channel. | D |
| 8.1.7 | The system shall restore calibration levels from a file saved under 8.1.3. *Priority: Low* | D |

## 9 Probe compensation check

**Priority: Medium**

This check needs a probe set to ×10, because the ×1 setting has no compensation adjustment.

| ID | Requirement | Verify |
|---|---|---|
| 9.1.1 | Before the check, the system shall tell the user to set the probe to ×10 and connect it from CH1 to the CAL output. | D |
| 9.1.2 | The system shall calculate the settled level as the mean of the last 25%† of each high half-period. | T |
| 9.1.3 | The system shall calculate the edge error as (mean level from 5 µs to 20 µs† after the rising edge, minus settled level) ÷ amplitude × 100%. | T |
| 9.1.4 | The system shall average the edge error over at least 5† periods. | T |
| 9.1.5 | The system shall report "Over-compensated" and FAIL when the edge error is greater than +5%†. | T |
| 9.1.6 | The system shall report "Under-compensated" and FAIL when the edge error is less than −5%†. | T |
| 9.1.7 | The system shall report "Compensated" and PASS when the edge error is from −5%† to +5%†. | T |
| 9.1.8 | The system shall make this check at a volts-per-division setting where the amplitude spans at least 50† ADC codes. | T |

## 10 Results and data files

**Priority: Medium**

| ID | Requirement | Verify |
|---|---|---|
| 10.1.1 | For each test, the system shall print the test name, measured value, unit, lower limit, upper limit and result. | T |
| 10.1.2 | The system shall print voltages in volts with two decimal places. | T |
| 10.1.3 | The system shall save a capture to a CSV file with one row per sample, containing time in seconds, CH1 volts and CH2 volts. *Priority: Low* | T |
| 10.1.4 | The system shall append each test result to a CSV log file with the local date and time. *Priority: Low* | T |

## 11 Hazards

Ranked by severity, then likelihood.

| ID | Hazard | Severity | Likelihood | Control |
|---|---|---|---|---|
| H-1 | The user connects a voltage above the scope's input rating (±5 V input range; protection to 35 V peak without external attenuation, reference 1) and damages the scope or the PC. | High | Low | 11.1.1 |
| H-2 | Calibration runs with a signal connected, and wrong offsets are stored in the scope. | Medium | Medium | 8.1.1, 8.1.2, 8.1.3 |
| H-3 | A wrong scale factor or a clipped signal gives a false PASS. | Medium | Medium | 5.2.5, 6.1.3, 6.1.4 |
| H-4 | A failed capture is reported as a measurement. | Medium | Low | 3.4.1, 3.4.2 |

| ID | Requirement | Priority | Verify |
|---|---|---|---|
| 11.1.1 | The README shall state the scope's maximum input voltage. | High | I |

## 12 Verification and traceability

### 12.1 Levels

| Level | Checks | Needs the scope |
|---|---|---|
| Unit test | Calculations, limits, settings checks and exit codes, using stored or generated samples | No |
| Integration test | SDK calls, calibration levels and captures | Yes |
| Acceptance test | A complete operation from the command line, using the CAL signal | Yes |

Each automated test names the requirement IDs it checks, for example `PeakToPeak_Req_7_1_2_PassesAtUpperLimit`.

### 12.2 Status of the current code

| Area | State | Requirements still open |
|---|---|---|
| 3 Core | Partly built | Command-line arguments, exit code 2 and error stream output |
| 4 Scope connection | Partly built | 4.1.5: the result of `dsoGetCalLevel` is not checked |
| 5 Signal acquisition | Data types only (`ScopeSettings`, `Capture`) | 5.1.1 to 5.2.5 |
| 6 to 10 | Not started | Each requirement |
| 11 Hazards | README statement added | The other controls depend on their own sections |

No automated tests exist yet.

## 13 Open items

| Item | What is needed | Affects |
|---|---|---|
| TBD-1 | Who will use the system, and how critical it is | 2.3 |
| TBD-2 | The independent reference voltage used to find the scale factors | 6.1.3, 6.1.4 |
| TBD-3 | A first capture that confirms the range of ADC codes | 2.5.3, 5.2.5 |
| † values | Approval or correction of each proposed value, after the first real measurements | 3.5, 5.2.2, 6.1.4, 7.1.2, 7.1.6, 8.1.6, 9.1 |

## 14 Change management

A change to a requirement is made in this file through a pull request that states the reason, the requirement IDs affected, and the effect on code and tests.

| Version | Date | Change |
|---|---|---|
| 0.1 | 2026-12-22 | First draft |
