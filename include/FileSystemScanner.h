#pragma once

#include <string>

class FileSystemScanner
{
public:
    void scan() const;

private:
    std::string getWindowsDirectoryPath() const;
    std::string getSystemDirectoryPath() const;
    std::string getTempDirectoryPath() const;

    std::string checkDirectory(const std::string& path) const;
    std::string checkFile(const std::string& path) const;
};