#include "devtool/scanner/Scanner.h"
#include "devtool/analysis/RuleEngine.h"

#include "devtool/performance/Benchmark.h"

#include "devtool/hardware/CPUInfo.h"
#include "devtool/hardware/MemoryInfo.h"

#include "devtool/simd/SIMDInfo.h"

#include "devtool/report/Report.h"

#include <filesystem>
#include <iostream>
#include <string>

namespace
{

void printHelp()
{
    std::cout
        << "\nDevTool by false-info\n"
        << "Cross-platform Code Analysis Toolkit\n\n"

        << "Usage:\n"

        << "  devtool <project-directory>\n"
        << "  devtool --hardware\n"
        << "  devtool --benchmark\n"
        << "  devtool --help\n\n";
}

}

int main(int argc, char* argv[])
{
    using namespace devtool;

    if (argc < 2)
    {
        printHelp();
        return 0;
    }

    const std::string command = argv[1];

    try
    {
        Report report;

        CPUDetector cpuDetector;
        MemoryDetector memoryDetector;
        SIMDDetector simdDetector;

        const auto cpu = cpuDetector.detect();
        const auto memory = memoryDetector.detect();
        const auto simd = simdDetector.detect();

        if (command == "--help")
        {
            printHelp();
            return 0;
        }

        if (command == "--hardware")
        {
            report.printHardware(cpu, memory, simd);
            return 0;
        }

        if (command == "--benchmark")
        {
            volatile std::uint64_t value = 0;

            Benchmark benchmark;

            auto result = benchmark.run(
                "Integer addition",
                [&value]()
                {
                    for (int i = 0; i < 10000; ++i)
                        value = value + static_cast<std::uint64_t>(i);
                },
                100
            );

            report.printBenchmark(result);

            return 0;
        }

        const std::filesystem::path project = command;

        Scanner scanner;

        const auto files = scanner.scan(project);

        RuleEngine engine;

        const auto findings = engine.analyze(files);

        std::cout << "\nScanned files: "
                  << files.size() << '\n';

        report.printHardware(cpu, memory, simd);

        report.printFindings(findings);

        report.saveJSON(findings, "devtool-report.json");

        std::cout << "\nReport saved: devtool-report.json\n";
    }
    catch (const std::exception& exception)
    {
        std::cerr << "\nDevTool error: "
                  << exception.what() << '\n';

        return 1;
    }

    return 0;
}
