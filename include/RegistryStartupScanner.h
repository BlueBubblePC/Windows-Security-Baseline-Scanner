#pragma once

#include <string>

class RegistryStartupScanner
{
public:
    void scan() const;

private:
    void scanRunKey(
        void* rootKey,
        const std::string& rootName,
        const std::string& subKeyPath
    ) const;
};