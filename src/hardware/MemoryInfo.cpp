#include "devtool/hardware/MemoryInfo.h"

#include <fstream>
#include <string>

#if defined(_WIN32)

#define NOMINMAX
#include <windows.h>

#elif defined(__linux__)

#include <cstdio>

#endif

namespace devtool
{

MemoryInfo MemoryDetector::detect() const
{
    MemoryInfo info;

#if defined(_WIN32)

    MEMORYSTATUSEX status{};

    status.dwLength = sizeof(status);

    if (GlobalMemoryStatusEx(&status))
    {
        info.totalBytes = status.ullTotalPhys;
        info.availableBytes = status.ullAvailPhys;
    }

#elif defined(__linux__)

    std::ifstream file("/proc/meminfo");

    std::string key;
    std::uint64_t value = 0;
    std::string unit;

    std::uint64_t total = 0;
    std::uint64_t available = 0;

    while (file >> key >> value >> unit)
    {
        if (key == "MemTotal:")
            total = value * 1024;

        else if (key == "MemAvailable:")
            available = value * 1024;
    }

    if (total > 0)
        info.totalBytes = total;

    if (available > 0)
        info.availableBytes = available;

#endif

    return info;
}

}
