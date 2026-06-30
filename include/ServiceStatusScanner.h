#pragma once

#include <string>
#include <vector>

class ServiceStatusScanner
{
public:
    void scan() const;

private:
    struct ServiceItem
    {
        std::string displayName;
        std::string serviceName;
    };

    std::string queryServiceStatus(const std::string& serviceName) const;
};