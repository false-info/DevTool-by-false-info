#include "devtool/report/Report.h"

#include <fstream>
#include <iomanip>
#include <iostream>

namespace devtool
{

namespace
{

std::string escapeJSON(const std::string& value)
{
    std::string result;

    for (char c : value)
    {
        switch (c)
        {
            case '"': result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;

            default:
                result += c;
                break;
        }
    }

    return result;
}

}

void Report::printHardware(
    const CPUInfo& cpu,
    const MemoryInfo& memory,
    const SIMDInfo& simd
) const
{
    std::cout << "\n=== HARDWARE INFORMATION ===\n";

    std::cout << "Architecture: "
              << cpu.architecture << '\n';

    std::cout << "CPU threads: "
              << cpu.logicalThreads << '\n';

    if (memory.totalBytes)
    {
        std::cout << "Total RAM: "
                  << (*memory.totalBytes / (1024 * 1024))
                  << " MB\n";
    }
    else
    {
        std::cout << "Total RAM: unavailable\n";
    }

    if (memory.availableBytes)
    {
        std::cout << "Available RAM: "
                  << (*memory.availableBytes / (1024 * 1024))
                  << " MB\n";
    }
    else
    {
        std::cout << "Available RAM: unavailable\n";
    }

    std::cout << "\nSIMD Features:\n";

    if (simd.supportedFeatures.empty())
        std::cout << "  No features detected\n";

    for (const auto& feature : simd.supportedFeatures)
        std::cout << "  - " << feature << '\n';
}

void Report::printFindings(
    const std::vector<Finding>& findings
) const
{
    std::cout << "\n=== CODE ANALYSIS ===\n";

    if (findings.empty())
    {
        std::cout << "No findings from the current rules.\n";
        return;
    }

    for (const auto& finding : findings)
    {
        std::cout << "\n[" << finding.ruleID << "] "
                  << finding.file << ':'
                  << finding.line << '\n';

        std::cout << "  " << finding.title << '\n';

        std::cout << "  " << finding.description << '\n';

        std::cout << "  Suggestion: "
                  << finding.suggestion << '\n';
    }

    std::cout << "\nTotal findings: "
              << findings.size() << '\n';
}

void Report::printBenchmark(
    const BenchmarkResult& result
) const
{
    std::cout << "\n=== BENCHMARK ===\n";

    std::cout << "Name: "
              << result.name << '\n';

    std::cout << std::fixed
              << std::setprecision(6);

    std::cout << "Average: "
              << result.averageMs << " ms\n";

    std::cout << "Median: "
              << result.medianMs << " ms\n";

    std::cout << "Minimum: "
              << result.minimumMs << " ms\n";

    std::cout << "Maximum: "
              << result.maximumMs << " ms\n";

    std::cout << "Iterations: "
              << result.iterations << '\n';
}

bool Report::saveJSON(
    const std::vector<Finding>& findings,
    const std::filesystem::path& path
) const
{
    std::ofstream file(path);

    if (!file)
        return false;

    file << "{\n";
    file << "  \"tool\": \"DevTool by false-info\",\n";
    file << "  \"findings\": [";

    for (std::size_t i = 0; i < findings.size(); ++i)
    {
        const auto& finding = findings[i];

        file << (i == 0 ? "\n" : ",\n");

        file << "    {\n";

        file << "      \"rule\": \""
             << escapeJSON(finding.ruleID) << "\",\n";

        file << "      \"file\": \""
             << escapeJSON(finding.file) << "\",\n";

        file << "      \"line\": "
             << finding.line << ",\n";

        file << "      \"title\": \""
             << escapeJSON(finding.title) << "\",\n";

        file << "      \"description\": \""
             << escapeJSON(finding.description) << "\",\n";

        file << "      \"suggestion\": \""
             << escapeJSON(finding.suggestion) << "\"\n";

        file << "    }";
    }

    if (!findings.empty())
        file << "\n  ";

    file << "]\n}\n";

    return file.good();
}

}
