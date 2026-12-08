#include "devtool/analysis/RuleEngine.h"
#include "devtool/performance/Benchmark.h"

#include <iostream>
#include <vector>

int main()
{
    int failures = 0;

    {
        devtool::SourceFile file;

        file.path = "Example.cpp";

        file.lines =
        {
            "void BeginPlay()",
            "{",
            "    GetAllActorsOfClass();",
            "}"
        };

        devtool::RuleEngine engine;

        const auto findings =
            engine.analyze({file});

        if (findings.size() != 1)
        {
            std::cerr << "RuleEngine test failed\n";
            ++failures;
        }
    }

    {
        int counter = 0;

        devtool::Benchmark benchmark;

        const auto result = benchmark.run(
            "Counter test",
            [&counter]()
            {
                ++counter;
            },
            10
        );

        if (result.iterations != 10 || counter != 10)
        {
            std::cerr << "Benchmark test failed\n";
            ++failures;
        }
    }

    if (failures != 0)
    {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }

    std::cout << "All tests passed!\n";

    return 0;
}
