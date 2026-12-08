#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace devtool
{

enum class Severity
{
    Info,
    Warning,
    Critical
};

struct Finding
{
    std::string ruleID;

    Severity severity = Severity::Warning;

    std::string file;

    std::size_t line = 0;

    std::string title;

    std::string description;

    std::string suggestion;
};

struct BenchmarkResult
{
    std::string name;

    double averageMs = 0.0;

    double medianMs = 0.0;

    double minimumMs = 0.0;

    double maximumMs = 0.0;

    std::uint64_t iterations = 0;
};

}
