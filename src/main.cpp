#include <iostream>

#include "SystemInfoScanner.h"

int main()
{
    std::cout << "========================================" << std::endl;
    std::cout << " Windows Security Baseline Scanner" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    std::cout << "[INFO] Version: 0.2.0" << std::endl;
    std::cout << "[INFO] Starting system information scan..." << std::endl;
    std::cout << std::endl;

    SystemInfoScanner scanner;
    scanner.scan();

    std::cout << std::endl;
    std::cout << "[INFO] Scan completed." << std::endl;

    return 0;
}