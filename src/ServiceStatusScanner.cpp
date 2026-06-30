#include "ServiceStatusScanner.h"

#include <windows.h>
#include <iostream>

std::string ServiceStatusScanner::queryServiceStatus(const std::string& serviceName) const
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

void ServiceStatusScanner::scan() const
{
    std::vector<ServiceItem> services = {
        { "Windows Firewall", "mpssvc" },
        { "Windows Update", "wuauserv" },
        { "Windows Defender", "WinDefend" },
        { "Windows Event Log", "EventLog" }
    };

    for (const auto& service : services)
    {
        std::cout << "[SERVICE] "
            << service.displayName
            << ": "
            << queryServiceStatus(service.serviceName)
            << std::endl;
    }
}