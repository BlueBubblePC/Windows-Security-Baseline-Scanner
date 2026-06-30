# Report Example

The following is an example of the generated TXT security baseline report.

```text
========================================
 Windows Security Baseline Scan Report
========================================

Generated Time: 2026-06-30 17:30:00
Application Version: 0.7.0

[System Information]
Computer Name: DESKTOP-XXXX
Current User: User
Windows Directory: C:\WINDOWS
System Directory: C:\WINDOWS\system32
Temp Directory: C:\Users\User\AppData\Local\Temp\
Processor Architecture: x64

[Service Status]
Windows Firewall: Running
Windows Update: Stopped
Windows Defender: Running
Windows Event Log: Running

[File System Baseline]
Event Log Directory: Exists (C:\WINDOWS\system32\winevt\Logs)
Hosts File: Exists (C:\WINDOWS\system32\drivers\etc\hosts)

[Registry Baseline]
HKLM Run Key: Accessible
HKCU Run Key: Accessible

[Risk Evaluation]
Overall Score: 100/100
Security Level: Good

[Disclaimer]
This report is generated for defensive security learning and host baseline inspection only.