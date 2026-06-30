# Windows Security Baseline Scanner



Windows Security Baseline Scanner is a lightweight Windows host security assessment tool developed in C++ with Windows API.

The project focuses on checking common Windows security baseline items, generating readable reports, and helping users understand the security status of a Windows host.

## Features

- [x] System information detection
- [x] Current user and computer name detection
- [x] Windows directory and system directory detection
- [x] Processor architecture detection
- [x] Windows Firewall service status check
- [x] Windows Update service status check
- [x] Windows Defender service status check
- [x] Windows Event Log service status check
- [x] Registry startup item inspection
- [x] Windows Event Log directory check
- [x] Hosts file existence check
- [x] Temp directory check
- [x] Security risk scoring
- [x] TXT security report generation
- [ ] HTML report export

## Tech Stack

* C++17
* Windows API
* Visual Studio 2022
* File I/O
* Registry API
* Windows Service Control Manager API
* Event Log related checking

## Project Structure

```text
Windows-Security-Baseline-Scanner
├── src
│   └── main.cpp
├── include
├── docs
├── reports
├── assets
│   └── screenshots
├── CMakeLists.txt
├── CMakePresets.example.json
├── README.md
├── LICENSE
├── CHANGELOG.md
└── .gitignore
```

## Roadmap

- [x] Initialize project structure
- [x] Add basic CMake build configuration
- [x] Add local CMake preset template
- [x] Add system information scanner
- [x] Add Windows service status scanner
- [x] Add registry startup item scanner
- [x] Add file system baseline scanner
- [x] Add security risk scoring system
- [x] Add TXT report export
- [ ] Add HTML report export
- [ ] Add screenshots and usage documentation
- [ ] Publish first GitHub release

## Getting Started


### Requirements

* Windows 10 or later
* Visual Studio 2022
* C++17 compiler
* Git

## Build

This project is developed with Visual Studio 2022 and CMake.

### Option 1: Open with Visual Studio 2022

1. Clone this repository.
2. Open the project folder with Visual Studio 2022.
3. If needed, copy `CMakePresets.example.json` to `CMakePresets.json`.
4. Adjust local compiler and Windows SDK paths in `CMakePresets.json`.
5. Build and run the project.

### Note

`CMakePresets.json` is ignored by Git because it may contain local absolute paths such as Visual Studio and Windows SDK installation directories.

## Example Output

```text
========================================
 Windows Security Baseline Scanner
========================================

[INFO] Version: 0.7.0
[INFO] Starting security baseline scan...

[SYSTEM] Computer Name: DESKTOP-XXXX
[SYSTEM] Current User: User
[SYSTEM] Windows Directory: C:\WINDOWS
[SYSTEM] System Directory: C:\WINDOWS\system32
[SYSTEM] Processor Architecture: x64

[SERVICE] Windows Firewall: Running
[SERVICE] Windows Update: Stopped
[SERVICE] Windows Defender: Running
[SERVICE] Windows Event Log: Running

[REGISTRY] HKLM Run: Accessible
[REGISTRY] HKLM Run Item: SecurityHealth = C:\Windows\system32\SecurityHealthSystray.exe
[REGISTRY] HKCU Run: Accessible
[REGISTRY] HKCU Run Item: OneDrive = ...
[FILESYSTEM] Windows Directory: Exists (C:\WINDOWS)
[FILESYSTEM] System Directory: Exists (C:\WINDOWS\system32)
[FILESYSTEM] Event Log Directory: Exists (C:\WINDOWS\system32\winevt\Logs)
[FILESYSTEM] Temp Directory: Exists (C:\Users\User\AppData\Local\Temp\)
[FILESYSTEM] Hosts File: Exists (C:\WINDOWS\system32\drivers\etc\hosts)
[RISK] Security Baseline Evaluation
[RISK] PASS - Windows Firewall service is running (+20/20)
[RISK] PASS - Windows Defender service is running (+20/20)
[RISK] PASS - Windows Event Log service is running (+15/15)
[RISK] PASS - Windows Update service is available (+10/10)
[RISK] PASS - Event log directory exists (+10/10)
[RISK] PASS - Hosts file exists (+5/5)
[RISK] PASS - HKLM startup registry key is accessible (+10/10)
[RISK] PASS - HKCU startup registry key is accessible (+10/10)
[RISK] Overall Score: 100/100
[RISK] Security Level: Good
[REPORT] TXT report generated: reports\security_report.txt

[INFO] Scan completed.
```

## Disclaimer

This project is intended for security learning, host configuration inspection, and defensive security research only.

It does not perform exploitation, privilege escalation, password cracking, or unauthorized access.

## License

This project is licensed under the Apache License 2.0.

## Screenshots

Screenshots will be added after the first stable release.

## Documentation

- [Usage Guide](docs/USAGE.md)
- [Report Example](docs/REPORT_EXAMPLE.md)
