#pragma once

#include <string>

class RiskScoringEngine
{
public:
    void evaluate() const;

private:
    struct ScoreItem
    {
        std::string name;
        int weight;
        bool passed;
        std::string detail;
    };

    std::string queryServiceStatus(const std::string& serviceName) const;

    bool isServiceRunning(const std::string& serviceName) const;
    bool isServiceAccessible(const std::string& serviceName) const;
    bool isDirectoryExists(const std::string& path) const;
    bool isFileExists(const std::string& path) const;
    bool isRegistryKeyAccessible(void* rootKey, const std::string& subKeyPath) const;

    std::string getSystemDirectoryPath() const;
    std::string getSecurityLevel(int score) const;
};