#include "FileSystemScanner.h"

#include <windows.h>

#include <iostream>
#include <string>

std::string FileSystemScanner::getWindowsDirectoryPath() const
{
    char buffer[MAX_PATH];

    UINT result = GetWindowsDirectoryA(buffer, MAX_PATH);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "";
}

std::string FileSystemScanner::getSystemDirectoryPath() const
{
    char buffer[MAX_PATH];

    UINT result = GetSystemDirectoryA(buffer, MAX_PATH);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "";
}

std::string FileSystemScanner::getTempDirectoryPath() const
{
    char buffer[MAX_PATH];

    DWORD result = GetTempPathA(MAX_PATH, buffer);

    if (result > 0 && result < MAX_PATH)
    {
        return std::string(buffer);
    }

    return "";
}

std::string FileSystemScanner::checkDirectory(const std::string& path) const
{
    if (path.empty())
    {
        return "Unknown";
    }

    DWORD attributes = GetFileAttributesA(path.c_str());

    if (attributes == INVALID_FILE_ATTRIBUTES)
    {
        return "Missing or Inaccessible";
    }

    if (attributes & FILE_ATTRIBUTE_DIRECTORY)
    {
        return "Exists";
    }

    return "Unexpected Type";
}

std::string FileSystemScanner::checkFile(const std::string& path) const
{
    if (path.empty())
    {
        return "Unknown";
    }

    DWORD attributes = GetFileAttributesA(path.c_str());

    if (attributes == INVALID_FILE_ATTRIBUTES)
    {
        return "Missing or Inaccessible";
    }

    if (!(attributes & FILE_ATTRIBUTE_DIRECTORY))
    {
        return "Exists";
    }

    return "Unexpected Type";
}

void FileSystemScanner::scan() const
{
    std::string windowsDirectory = getWindowsDirectoryPath();
    std::string systemDirectory = getSystemDirectoryPath();
    std::string tempDirectory = getTempDirectoryPath();

    std::string eventLogDirectory = systemDirectory + "\\winevt\\Logs";
    std::string hostsFile = systemDirectory + "\\drivers\\etc\\hosts";

    std::cout << "[FILESYSTEM] Windows Directory: "
        << checkDirectory(windowsDirectory)
        << " ("
        << windowsDirectory
        << ")"
        << std::endl;

    std::cout << "[FILESYSTEM] System Directory: "
        << checkDirectory(systemDirectory)
        << " ("
        << systemDirectory
        << ")"
        << std::endl;

    std::cout << "[FILESYSTEM] Event Log Directory: "
        << checkDirectory(eventLogDirectory)
        << " ("
        << eventLogDirectory
        << ")"
        << std::endl;

    std::cout << "[FILESYSTEM] Temp Directory: "
        << checkDirectory(tempDirectory)
        << " ("
        << tempDirectory
        << ")"
        << std::endl;

    std::cout << "[FILESYSTEM] Hosts File: "
        << checkFile(hostsFile)
        << " ("
        << hostsFile
        << ")"
        << std::endl;
}