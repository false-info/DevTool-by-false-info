#include "devtool/performance/Benchmark.h"

#include <algorithm>
#include <chrono>
#include <stdexcept>
#include <vector>

namespace devtool
{

BenchmarkResult Benchmark::run(
    const std::string& name,
    const std::function<void()>& function,
    std::uint64_t iterations
) const
{
    if (!function)
        throw std::invalid_argument("Benchmark function is empty.");

    if (iterations == 0)
        throw std::invalid_argument("Iterations must be greater than zero.");

    using Clock = std::chrono::steady_clock;

    std::vector<double> times;

    times.reserve(static_cast<std::size_t>(iterations));

    for (std::uint64_t i = 0; i < iterations; ++i)
    {
        const auto start = Clock::now();

        function();

        const auto end = Clock::now();

        const double elapsed =
            std::chrono::duration<double, std::milli>(
                end - start
            ).count();

        times.push_back(elapsed);
    }

    std::sort(times.begin(), times.end());

    double total = 0.0;

    for (double time : times)
        total += time;

    BenchmarkResult result;

    result.name = name;
    result.iterations = iterations;

    result.averageMs = total / static_cast<double>(iterations);

    result.minimumMs = times.front();
    result.maximumMs = times.back();

    const std::size_t middle = times.size() / 2;

    if (times.size() % 2 == 0)
    {
        result.medianMs =
            (times[middle - 1] + times[middle]) / 2.0;
    }
    else
    {
        result.medianMs = times[middle];
    }

    return result;
}

}
