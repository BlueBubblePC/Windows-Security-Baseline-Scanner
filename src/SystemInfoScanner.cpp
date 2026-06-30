#include "SystemInfoScanner.h"

#include <windows.h>
#include <Lmcons.h>

#include <iostream>
#include <string>

std::string SystemInfoScanner::getComputerName() const
{
    char buffer[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD size = sizeof(buffer);

    if (GetComputerNameA(buffer, &size))
    {
        return std::string(buffer);
    }

    return "Unknown";
}

std::string SystemInfoScanner::getCurrentUser() const
{
    char buffer[UNLEN + 1];
    DWORD size = sizeof(buffer);

    if (GetUserNameA(buffer, &size))
    {
        return std::string(buffer);
    }

    return "Unknown";
}

std::string SystemInfoScanner::getWindowsDirectoryPath() const
{
    char buffer[MAX_PATH];

    UINT result = GetWindowsDirectoryA(buffer, MAX_PATH);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "Unknown";
}

std::string SystemInfoScanner::getSystemDirectoryPath() const
{
    char buffer[MAX_PATH];

    UINT result = GetSystemDirectoryA(buffer, MAX_PATH);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "Unknown";
}

std::string SystemInfoScanner::getProcessorArchitecture() const
{
    SYSTEM_INFO systemInfo;
    GetNativeSystemInfo(&systemInfo);

    switch (systemInfo.wProcessorArchitecture)
    {
    case PROCESSOR_ARCHITECTURE_AMD64:
        return "x64";
    case PROCESSOR_ARCHITECTURE_INTEL:
        return "x86";
    case PROCESSOR_ARCHITECTURE_ARM:
        return "ARM";
    case PROCESSOR_ARCHITECTURE_ARM64:
        return "ARM64";
    default:
        return "Unknown";
    }
}

void SystemInfoScanner::scan() const
{
    std::cout << "[SYSTEM] Computer Name: " << getComputerName() << std::endl;
    std::cout << "[SYSTEM] Current User: " << getCurrentUser() << std::endl;
    std::cout << "[SYSTEM] Windows Directory: " << getWindowsDirectoryPath() << std::endl;
    std::cout << "[SYSTEM] System Directory: " << getSystemDirectoryPath() << std::endl;
    std::cout << "[SYSTEM] Processor Architecture: " << getProcessorArchitecture() << std::endl;
}