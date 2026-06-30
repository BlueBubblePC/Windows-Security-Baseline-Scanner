cmake_minimum_required(VERSION 3.16)

project(WindowsSecurityBaselineScanner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(WindowsSecurityBaselineScanner
    src/main.cpp
    src/SystemInfoScanner.cpp
    src/ServiceStatusScanner.cpp
    src/RegistryStartupScanner.cpp
    src/FileSystemScanner.cpp
    src/RiskScoringEngine.cpp
    src/ReportGenerator.cpp
)

target_include_directories(WindowsSecurityBaselineScanner
    PRIVATE
        include
)

target_link_libraries(WindowsSecurityBaselineScanner
    PRIVATE
        Advapi32
)