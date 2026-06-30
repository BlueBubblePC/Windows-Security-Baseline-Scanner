#pragma once

#include <string>

class ReportGenerator
{
public:
    void generateTxtReport() const;

private:
    std::string getCurrentTimeString() const;

    std::string getComputerName() const;
    std::string getCurrentUser() const;
    std::string getWindowsDirectoryPath() const;
    std::string getSystemDirectoryPath() const;
    std::string getTempDirectoryPath() const;
    std::string getProcessorArchitecture() const;

    std::string queryServiceStatus(const std::string& serviceName) const;

    bool isDirectoryExists(const std::string& path) const;
    bool isFileExists(const std::string& path) const;
    bool isRegistryKeyAccessible(void* rootKey, const std::string& subKeyPath) const;

    int calculateSecurityScore() const;
    std::string getSecurityLevel(int score) const;
};