#include <iostream>

#include "SystemInfoScanner.h"
#include "ServiceStatusScanner.h"
#include "RegistryStartupScanner.h"
#include "FileSystemScanner.h"
#include "RiskScoringEngine.h"
#include "ReportGenerator.h"

int main()
{
    std::cout << "========================================" << std::endl;
    std::cout << " Windows Security Baseline Scanner" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    std::cout << "[INFO] Version: 0.7.0" << std::endl;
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

    FileSystemScanner fileSystemScanner;
    fileSystemScanner.scan();

    std::cout << std::endl;

    RiskScoringEngine riskScoringEngine;
    riskScoringEngine.evaluate();

    std::cout << std::endl;

    ReportGenerator reportGenerator;
    reportGenerator.generateTxtReport();

    std::cout << std::endl;
    std::cout << "[INFO] Scan completed." << std::endl;

    return 0;
}