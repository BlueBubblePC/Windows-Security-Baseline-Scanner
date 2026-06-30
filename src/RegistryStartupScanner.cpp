#include "RegistryStartupScanner.h"

#include <windows.h>

#include <iostream>
#include <string>
#include <vector>

void RegistryStartupScanner::scanRunKey(
    void* rootKey,
    const std::string& rootName,
    const std::string& subKeyPath
) const
{
    HKEY hRootKey = static_cast<HKEY>(rootKey);
    HKEY hKey = nullptr;

    LONG openResult = RegOpenKeyExA(
        hRootKey,
        subKeyPath.c_str(),
        0,
        KEY_READ,
        &hKey
    );

    if (openResult != ERROR_SUCCESS)
    {
        std::cout << "[REGISTRY] "
            << rootName
            << " Run: Unable to access"
            << std::endl;
        return;
    }

    std::cout << "[REGISTRY] "
        << rootName
        << " Run: Accessible"
        << std::endl;

    DWORD valueCount = 0;
    DWORD maxValueNameLength = 0;
    DWORD maxValueDataLength = 0;

    LONG queryResult = RegQueryInfoKeyA(
        hKey,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        &valueCount,
        &maxValueNameLength,
        &maxValueDataLength,
        nullptr,
        nullptr
    );

    if (queryResult != ERROR_SUCCESS)
    {
        std::cout << "[REGISTRY] "
            << rootName
            << " Run: Failed to query key information"
            << std::endl;

        RegCloseKey(hKey);
        return;
    }

    if (valueCount == 0)
    {
        std::cout << "[REGISTRY] "
            << rootName
            << " Run: No startup items found"
            << std::endl;

        RegCloseKey(hKey);
        return;
    }

    maxValueNameLength += 1;
    maxValueDataLength += 1;

    std::vector<char> valueName(maxValueNameLength);
    std::vector<unsigned char> valueData(maxValueDataLength);

    for (DWORD index = 0; index < valueCount; ++index)
    {
        DWORD nameSize = maxValueNameLength;
        DWORD dataSize = maxValueDataLength;
        DWORD valueType = 0;

        std::fill(valueName.begin(), valueName.end(), '\0');
        std::fill(valueData.begin(), valueData.end(), 0);

        LONG enumResult = RegEnumValueA(
            hKey,
            index,
            valueName.data(),
            &nameSize,
            nullptr,
            &valueType,
            valueData.data(),
            &dataSize
        );

        if (enumResult == ERROR_SUCCESS)
        {
            std::string name(valueName.data());

            std::string data;

            if (valueType == REG_SZ || valueType == REG_EXPAND_SZ)
            {
                data = reinterpret_cast<char*>(valueData.data());
            }
            else
            {
                data = "[Non-string registry value]";
            }

            std::cout << "[REGISTRY] "
                << rootName
                << " Run Item: "
                << name
                << " = "
                << data
                << std::endl;
        }
    }

    RegCloseKey(hKey);
}

void RegistryStartupScanner::scan() const
{
    const std::string runPath = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";

    scanRunKey(
        HKEY_LOCAL_MACHINE,
        "HKLM",
        runPath
    );

    scanRunKey(
        HKEY_CURRENT_USER,
        "HKCU",
        runPath
    );
}