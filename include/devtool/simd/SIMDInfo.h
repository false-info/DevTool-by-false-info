#pragma once

#include <string>
#include <vector>

namespace devtool
{

struct SIMDInfo
{
    std::vector<std::string> supportedFeatures;
};

class SIMDDetector
{
public:

    SIMDInfo detect() const;
};

}
