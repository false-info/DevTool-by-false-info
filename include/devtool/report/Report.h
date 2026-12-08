#pragma once

#include "devtool/core/Types.h"

#include "devtool/hardware/CPUInfo.h"
#include "devtool/hardware/MemoryInfo.h"
#include "devtool/simd/SIMDInfo.h"

#include <filesystem>
#include <vector>

namespace devtool
{

class Report
{
public:

    void printHardware(
        const CPUInfo& cpu,
        const MemoryInfo& memory,
        const SIMDInfo& simd
    ) const;

    void printFindings(
        const std::vector<Finding>& findings
    ) const;

    void printBenchmark(
        const BenchmarkResult& result
    ) const;

    bool saveJSON(
        const std::vector<Finding>& findings,
        const std::filesystem::path& path
    ) const;
};

}
