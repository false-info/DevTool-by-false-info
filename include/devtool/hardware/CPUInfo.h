#pragma once

#include <string>
#include <vector>

namespace devtool
{

struct CPUInfo
{
    std::string architecture;

    std::string vendor;

    std::string brand;

    int logicalThreads = 0;

    std::vector<std::string> features;
};

class CPUDetector
{
public:

    CPUInfo detect() const;
};

}
