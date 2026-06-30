#pragma once

#include <string>

class SystemInfoScanner
{
public:
    void scan() const;

private:
    std::string getComputerName() const;
    std::string getCurrentUser() const;
    std::string getWindowsDirectoryPath() const;
    std::string getSystemDirectoryPath() const;
    std::string getProcessorArchitecture() const;
};