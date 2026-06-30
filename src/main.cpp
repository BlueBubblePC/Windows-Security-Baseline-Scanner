#include <iostream>

#include "SystemInfoScanner.h"
#include "ServiceStatusScanner.h"

int main()
{
    std::cout << "========================================" << std::endl;
    std::cout << " Windows Security Baseline Scanner" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    std::cout << "[INFO] Version: 0.3.0" << std::endl;
    std::cout << "[INFO] Starting security baseline scan..." << std::endl;
    std::cout << std::endl;

    SystemInfoScanner systemInfoScanner;
    systemInfoScanner.scan();

    std::cout << std::endl;

    ServiceStatusScanner serviceStatusScanner;
    serviceStatusScanner.scan();

    std::cout << std::endl;
    std::cout << "[INFO] Scan completed." << std::endl;

    return 0;
}