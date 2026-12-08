#pragma once

#include <cstdint>
#include <optional>

namespace devtool
{

struct MemoryInfo
{
    std::optional<std::uint64_t> totalBytes;

    std::optional<std::uint64_t> availableBytes;
};

class MemoryDetector
{
public:

    MemoryInfo detect() const;
};

}
