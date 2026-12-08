#pragma once

#include "devtool/core/Types.h"

#include <cstdint>
#include <functional>
#include <string>

namespace devtool
{

class Benchmark
{
public:

    BenchmarkResult run(
        const std::string& name,
        const std::function<void()>& function,
        std::uint64_t iterations = 100
    ) const;
};

}
