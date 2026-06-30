#include "RiskScoringEngine.h"

#include <windows.h>

#include <iostream>
#include <string>
#include <vector>

std::string RiskScoringEngine::queryServiceStatus(const std::string& serviceName) const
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

bool RiskScoringEngine::isServiceRunning(const std::string& serviceName) const
{
    return queryServiceStatus(serviceName) == "Running";
}

bool RiskScoringEngine::isServiceAccessible(const std::string& serviceName) const
{
    std::string status = queryServiceStatus(serviceName);

    return status != "Not Found"
        && status != "Access Denied"
        && status != "Unable to Open"
        && status != "Unable to open Service Control Manager"
        && status != "Query Failed";
}

bool RiskScoringEngine::isDirectoryExists(const std::string& path) const
{
    if (path.empty())
    {
        return false;
    }

    DWORD attributes = GetFileAttributesA(path.c_str());

    return attributes != INVALID_FILE_ATTRIBUTES
        && (attributes & FILE_ATTRIBUTE_DIRECTORY);
}

bool RiskScoringEngine::isFileExists(const std::string& path) const
{
    if (path.empty())
    {
        return false;
    }

    DWORD attributes = GetFileAttributesA(path.c_str());

    return attributes != INVALID_FILE_ATTRIBUTES
        && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

bool RiskScoringEngine::isRegistryKeyAccessible(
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

std::string RiskScoringEngine::getSystemDirectoryPath() const
{
    char buffer[MAX_PATH];

    UINT result = GetSystemDirectoryA(buffer, MAX_PATH);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "";
}

std::string RiskScoringEngine::getSecurityLevel(int score) const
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

void RiskScoringEngine::evaluate() const
{
    std::string systemDirectory = getSystemDirectoryPath();
    std::string eventLogDirectory = systemDirectory + "\\winevt\\Logs";
    std::string hostsFile = systemDirectory + "\\drivers\\etc\\hosts";
    std::string runPath = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";

    std::vector<ScoreItem> scoreItems = {
        {
            "Windows Firewall service is running",
            20,
            isServiceRunning("mpssvc"),
            "Firewall service protects the host from unauthorized inbound connections."
        },
        {
            "Windows Defender service is running",
            20,
            isServiceRunning("WinDefend"),
            "Windows Defender provides built-in malware protection."
        },
        {
            "Windows Event Log service is running",
            15,
            isServiceRunning("EventLog"),
            "Event Log service is required for system auditing and security investigation."
        },
        {
            "Windows Update service is available",
            10,
            isServiceAccessible("wuauserv"),
            "Windows Update service should exist and be accessible."
        },
        {
            "Event log directory exists",
            10,
            isDirectoryExists(eventLogDirectory),
            eventLogDirectory
        },
        {
            "Hosts file exists",
            5,
            isFileExists(hostsFile),
            hostsFile
        },
        {
            "HKLM startup registry key is accessible",
            10,
            isRegistryKeyAccessible(HKEY_LOCAL_MACHINE, runPath),
            "Machine-wide startup registry key can be inspected."
        },
        {
            "HKCU startup registry key is accessible",
            10,
            isRegistryKeyAccessible(HKEY_CURRENT_USER, runPath),
            "Current-user startup registry key can be inspected."
        }
    };

    int totalScore = 0;
    int maxScore = 0;

    std::cout << "[RISK] Security Baseline Evaluation" << std::endl;

    for (const auto& item : scoreItems)
    {
        maxScore += item.weight;

        if (item.passed)
        {
            totalScore += item.weight;
        }

        std::cout << "[RISK] "
            << (item.passed ? "PASS" : "FAIL")
            << " - "
            << item.name
            << " (+"
            << (item.passed ? item.weight : 0)
            << "/"
            << item.weight
            << ")"
            << std::endl;
    }

    std::cout << "[RISK] Overall Score: "
        << totalScore
        << "/"
        << maxScore
        << std::endl;

    std::cout << "[RISK] Security Level: "
        << getSecurityLevel(totalScore)
        << std::endl;
}