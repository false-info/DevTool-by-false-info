#include "devtool/hardware/CPUInfo.h"

#include <thread>

namespace devtool
{

CPUInfo CPUDetector::detect() const
{
    CPUInfo info;

    info.logicalThreads =
        static_cast<int>(std::thread::hardware_concurrency());

#if defined(__x86_64__) || defined(_M_X64)

    info.architecture = "x86_64";

#elif defined(__aarch64__) || defined(_M_ARM64)

    info.architecture = "ARM64";

#elif defined(__i386__) || defined(_M_IX86)

    info.architecture = "x86";

#elif defined(__arm__) || defined(_M_ARM)

    info.architecture = "ARM";

#else

    info.architecture = "Unknown";

#endif

    info.vendor = "Not detected";
    info.brand = "Not detected";

    return info;
}

}
