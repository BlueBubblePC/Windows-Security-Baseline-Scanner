# Changelog

All notable changes to this project will be documented in this file.

The format is based on Keep a Changelog style, and this project follows semantic versioning.

## [0.7.0] - 2026-06-30

### Added

- Added `ReportGenerator` module.
- Added TXT security report generation.
- Added report directory creation.
- Added system information section in generated report.
- Added service status section in generated report.
- Added file system baseline section in generated report.
- Added registry baseline section in generated report.
- Added risk evaluation section in generated report.

### Changed

- Updated application version to `0.7.0`.
- Updated README feature list and example output.

## [0.6.0] - 2026-06-30

### Added

- Added `RiskScoringEngine` module.
- Added weighted security baseline scoring mechanism.
- Added service-based scoring items.
- Added file system based scoring items.
- Added registry accessibility based scoring items.
- Added security level classification.

### Changed

- Updated application version to `0.6.0`.
- Updated README feature list and example output.

## [0.5.0] - 2026-06-30

### Added

- Added `FileSystemScanner` module.
- Added Windows directory existence check.
- Added system directory existence check.
- Added Windows Event Log directory existence check.
- Added temp directory existence check.
- Added hosts file existence check.

### Changed

- Updated application version to `0.5.0`.

- Updated README feature list and example output.
## [0.4.0] - 2026-06-30

### Added

- Added `RegistryStartupScanner` module.
- Added HKLM startup item inspection.
- Added HKCU startup item inspection.
- Added registry value enumeration for startup entries.
- Added startup item output to console.

### Changed

- Updated application version to `0.4.0`.
- Updated README feature list and example output.

## [0.3.0] - 2026-06-30

### Added

- Added `ServiceStatusScanner` module.
- Added Windows Firewall service status detection.
- Added Windows Update service status detection.
- Added Windows Defender service status detection.
- Added Windows Event Log service status detection.
- Added service status query through Windows Service Control Manager API.

### Changed

- Updated application version to `0.3.0`.
- Updated README feature list and example output.
- Updated CMake configuration to link `Advapi32`.

## [0.2.0] - 2026-06-30

### Added

- Added `SystemInfoScanner` module.
- Added computer name detection.
- Added current user detection.
- Added Windows directory detection.
- Added system directory detection.
- Added processor architecture detection.

### Changed

- Updated application version to `0.2.0`.
- Updated README feature list and example output.

## [0.1.0] - 2026-06-30

### Added

- Initialized project directory structure.
- Added basic C++ entry file.
- Added CMake build configuration.
- Added CMake preset example file.
- Added README documentation.
- Added Git ignore rules.
- Added Apache License 2.0 declaration.
- Added initial project roadmap.

### Notes

- Local `CMakePresets.json` is ignored because it may contain machine-specific Visual Studio and Windows SDK paths.
- `CMakePresets.example.json` is provided as a template for local build configuration.