#include "ReportGenerator.h"

#include <windows.h>
#include <Lmcons.h>

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::string ReportGenerator::getCurrentTimeString() const
{
    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);

    std::tm localTime;
    localtime_s(&localTime, &currentTime);

    std::ostringstream oss;
    oss << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");

    return oss.str();
}

std::string ReportGenerator::getComputerName() const
{
    char buffer[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD size = sizeof(buffer);

    if (GetComputerNameA(buffer, &size))
    {
        return std::string(buffer);
    }

    return "Unknown";
}

std::string ReportGenerator::getCurrentUser() const
{
    char buffer[UNLEN + 1];
    DWORD size = sizeof(buffer);

    if (GetUserNameA(buffer, &size))
    {
        return std::string(buffer);
    }

    return "Unknown";
}

std::string ReportGenerator::getWindowsDirectoryPath() const
{
    char buffer[MAX_PATH];

    UINT result = GetWindowsDirectoryA(buffer, MAX_PATH);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "Unknown";
}

std::string ReportGenerator::getSystemDirectoryPath() const
{
    char buffer[MAX_PATH];

    UINT result = GetSystemDirectoryA(buffer, MAX_PATH);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "";
}

std::string ReportGenerator::getTempDirectoryPath() const
{
    char buffer[MAX_PATH];

    DWORD result = GetTempPathA(MAX_PATH, buffer);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "Unknown";
}

std::string ReportGenerator::getProcessorArchitecture() const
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

std::string ReportGenerator::queryServiceStatus(const std::string& serviceName) const
{
    SC_HANDLE serviceControlManager = OpenSCManagerA(
        nullptr,
        nullptr,
        SC_MANAGER_CONNECT
    );

    if (serviceControlManager == nullptr)
    {
        return "Unable to open Service Control Manager";
    }

    SC_HANDLE service = OpenServiceA(
        serviceControlManager,
        serviceName.c_str(),
        SERVICE_QUERY_STATUS
    );

    if (service == nullptr)
    {
        CloseServiceHandle(serviceControlManager);

        DWORD errorCode = GetLastError();

        if (errorCode == ERROR_SERVICE_DOES_NOT_EXIST)
        {
            return "Not Found";
        }

        if (errorCode == ERROR_ACCESS_DENIED)
        {
            return "Access Denied";
        }

        return "Unable to Open";
    }

    SERVICE_STATUS_PROCESS serviceStatus;
    DWORD bytesNeeded = 0;

    BOOL queryResult = QueryServiceStatusEx(
        service,
        SC_STATUS_PROCESS_INFO,
        reinterpret_cast<LPBYTE>(&serviceStatus),
        sizeof(SERVICE_STATUS_PROCESS),
        &bytesNeeded
    );

    std::string result;

    if (!queryResult)
    {
        result = "Query Failed";
    }
    else
    {
        switch (serviceStatus.dwCurrentState)
        {
        case SERVICE_RUNNING:
            result = "Running";
            break;
        case SERVICE_STOPPED:
            result = "Stopped";
            break;
        case SERVICE_PAUSED:
            result = "Paused";
            break;
        case SERVICE_START_PENDING:
            result = "Start Pending";
            break;
        case SERVICE_STOP_PENDING:
            result = "Stop Pending";
            break;
        default:
            result = "Unknown";
            break;
        }
    }

    CloseServiceHandle(service);
    CloseServiceHandle(serviceControlManager);

    return result;
}

bool ReportGenerator::isDirectoryExists(const std::string& path) const
{
    if (path.empty())
    {
        return false;
    }

    DWORD attributes = GetFileAttributesA(path.c_str());

    return attributes != INVALID_FILE_ATTRIBUTES
        && (attributes & FILE_ATTRIBUTE_DIRECTORY);
}

bool ReportGenerator::isFileExists(const std::string& path) const
{
    if (path.empty())
    {
        return false;
    }

    DWORD attributes = GetFileAttributesA(path.c_str());

    return attributes != INVALID_FILE_ATTRIBUTES
        && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

bool ReportGenerator::isRegistryKeyAccessible(
    void* rootKey,
    const std::string& subKeyPath
) const
{
    HKEY hRootKey = static_cast<HKEY>(rootKey);
    HKEY hKey = nullptr;

    LONG result = RegOpenKeyExA(
        hRootKey,
        subKeyPath.c_str(),
        0,
        KEY_READ,
        &hKey
    );

    if (result == ERROR_SUCCESS)
    {
        RegCloseKey(hKey);
        return true;
    }

    return false;
}

int ReportGenerator::calculateSecurityScore() const
{
    std::string systemDirectory = getSystemDirectoryPath();
    std::string eventLogDirectory = systemDirectory + "\\winevt\\Logs";
    std::string hostsFile = systemDirectory + "\\drivers\\etc\\hosts";
    std::string runPath = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";

    int score = 0;

    if (queryServiceStatus("mpssvc") == "Running")
    {
        score += 20;
    }

    if (queryServiceStatus("WinDefend") == "Running")
    {
        score += 20;
    }

    if (queryServiceStatus("EventLog") == "Running")
    {
        score += 15;
    }

    std::string windowsUpdateStatus = queryServiceStatus("wuauserv");

    if (windowsUpdateStatus != "Not Found"
        && windowsUpdateStatus != "Access Denied"
        && windowsUpdateStatus != "Unable to Open"
        && windowsUpdateStatus != "Unable to open Service Control Manager"
        && windowsUpdateStatus != "Query Failed")
    {
        score += 10;
    }

    if (isDirectoryExists(eventLogDirectory))
    {
        score += 10;
    }

    if (isFileExists(hostsFile))
    {
        score += 5;
    }

    if (isRegistryKeyAccessible(HKEY_LOCAL_MACHINE, runPath))
    {
        score += 10;
    }

    if (isRegistryKeyAccessible(HKEY_CURRENT_USER, runPath))
    {
        score += 10;
    }

    return score;
}

std::string ReportGenerator::getSecurityLevel(int score) const
{
    if (score >= 85)
    {
        return "Good";
    }

    if (score >= 70)
    {
        return "Medium";
    }

    if (score >= 50)
    {
        return "Warning";
    }

    return "High Risk";
}

void ReportGenerator::generateTxtReport() const
{
    std::filesystem::create_directories("reports");

    const std::string reportPath = "reports\\security_report.txt";

    std::ofstream report(reportPath);

    if (!report.is_open())
    {
        std::cout << "[REPORT] Failed to create TXT report." << std::endl;
        return;
    }

    std::string systemDirectory = getSystemDirectoryPath();
    std::string eventLogDirectory = systemDirectory + "\\winevt\\Logs";
    std::string hostsFile = systemDirectory + "\\drivers\\etc\\hosts";
    std::string runPath = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";

    int score = calculateSecurityScore();

    report << "========================================" << std::endl;
    report << " Windows Security Baseline Scan Report" << std::endl;
    report << "========================================" << std::endl;
    report << std::endl;

    report << "Generated Time: " << getCurrentTimeString() << std::endl;
    report << "Application Version: 0.7.0" << std::endl;
    report << std::endl;

    report << "[System Information]" << std::endl;
    report << "Computer Name: " << getComputerName() << std::endl;
    report << "Current User: " << getCurrentUser() << std::endl;
    report << "Windows Directory: " << getWindowsDirectoryPath() << std::endl;
    report << "System Directory: " << systemDirectory << std::endl;
    report << "Temp Directory: " << getTempDirectoryPath() << std::endl;
    report << "Processor Architecture: " << getProcessorArchitecture() << std::endl;
    report << std::endl;

    report << "[Service Status]" << std::endl;
    report << "Windows Firewall: " << queryServiceStatus("mpssvc") << std::endl;
    report << "Windows Update: " << queryServiceStatus("wuauserv") << std::endl;
    report << "Windows Defender: " << queryServiceStatus("WinDefend") << std::endl;
    report << "Windows Event Log: " << queryServiceStatus("EventLog") << std::endl;
    report << std::endl;

    report << "[File System Baseline]" << std::endl;
    report << "Event Log Directory: "
        << (isDirectoryExists(eventLogDirectory) ? "Exists" : "Missing or Inaccessible")
        << " ("
        << eventLogDirectory
        << ")"
        << std::endl;

    report << "Hosts File: "
        << (isFileExists(hostsFile) ? "Exists" : "Missing or Inaccessible")
        << " ("
        << hostsFile
        << ")"
        << std::endl;
    report << std::endl;

    report << "[Registry Baseline]" << std::endl;
    report << "HKLM Run Key: "
        << (isRegistryKeyAccessible(HKEY_LOCAL_MACHINE, runPath) ? "Accessible" : "Unable to Access")
        << std::endl;

    report << "HKCU Run Key: "
        << (isRegistryKeyAccessible(HKEY_CURRENT_USER, runPath) ? "Accessible" : "Unable to Access")
        << std::endl;
    report << std::endl;

    report << "[Risk Evaluation]" << std::endl;
    report << "Overall Score: " << score << "/100" << std::endl;
    report << "Security Level: " << getSecurityLevel(score) << std::endl;
    report << std::endl;

    report << "[Disclaimer]" << std::endl;
    report << "This report is generated for defensive security learning and host baseline inspection only." << std::endl;

    report.close();

    std::cout << "[REPORT] TXT report generated: " << reportPath << std::endl;
}