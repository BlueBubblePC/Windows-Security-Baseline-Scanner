# Usage Guide

## Overview

Windows Security Baseline Scanner is a lightweight Windows host security inspection tool.

It checks common Windows security baseline items, including system information, service status, registry startup entries, file system paths, and risk scoring.

## Requirements

- Windows 10 or later
- Visual Studio 2022
- C++17 compiler
- CMake
- Windows SDK

## Build

This project uses CMake.

If your environment requires a local CMake preset, copy:

```text
CMakePresets.example.json
to:

CMakePresets.json

Then adjust the Visual Studio and Windows SDK paths according to your local machine.

CMakePresets.json is ignored by Git because it may contain machine-specific absolute paths.

Run

Open the project folder with Visual Studio 2022, build the project, and run the generated executable.

The program will print scan results in the console and generate a TXT report.

Report Output

The TXT report is generated at runtime under:

reports/security_report.txt

When running inside Visual Studio CMake build output, the report may appear under:

out/build/x64-debug/reports/security_report.txt
Notes

This tool is designed for defensive security learning and host baseline inspection only.

It does not perform exploitation, password cracking, privilege escalation, or unauthorized access.
