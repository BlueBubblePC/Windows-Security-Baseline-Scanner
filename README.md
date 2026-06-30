# Windows Security Baseline Scanner



Windows Security Baseline Scanner is a lightweight Windows host security assessment tool developed in C++ with Windows API.

The project focuses on checking common Windows security baseline items, generating readable reports, and helping users understand the security status of a Windows host.

## Features

* System information detection
* Current user and computer name detection
* Windows Firewall service status check
* Windows Update service status check
* Windows Event Log directory check
* Registry startup item inspection
* Security scan report generation
* Real-time console output
* Planned support for HTML report export
* Planned support for risk scoring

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
- [ ] Add system information scanner
- [ ] Add Windows service status scanner
- [ ] Add registry startup item scanner
- [ ] Add event log summary scanner
- [ ] Add security risk scoring system
- [ ] Add TXT report export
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

[INFO] Project initialized successfully.
[INFO] Version: 0.1.0
```

## Disclaimer

This project is intended for security learning, host configuration inspection, and defensive security research only.

It does not perform exploitation, privilege escalation, password cracking, or unauthorized access.

## License

This project is licensed under the Apache License 2.0.
