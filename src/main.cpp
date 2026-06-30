#include <iostream>

#include "SystemInfoScanner.h"
#include "ServiceStatusScanner.h"
#include "RegistryStartupScanner.h"

int main()
{
    std::cout << "========================================" << std::endl;
    std::cout << " Windows Security Baseline Scanner" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    std::cout << "[INFO] Version: 0.4.0" << std::endl;
    std::cout << "[INFO] Starting security baseline scan..." << std::endl;
    std::cout << std::endl;

    SystemInfoScanner systemInfoScanner;
    systemInfoScanner.scan();

    std::cout << std::endl;

    ServiceStatusScanner serviceStatusScanner;
    serviceStatusScanner.scan();

    std::cout << std::endl;

    RegistryStartupScanner registryStartupScanner;
    registryStartupScanner.scan();

    std::cout << std::endl;
    std::cout << "[INFO] Scan completed." << std::endl;

    return 0;
}