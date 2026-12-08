#include "devtool/analysis/RuleEngine.h"

#include <array>
#include <string_view>

namespace devtool
{

namespace
{

struct Rule
{
    std::string_view id;
    std::string_view pattern;
    std::string_view title;
    std::string_view description;
    std::string_view suggestion;
};

constexpr std::array rules =
{
    Rule
    {
        "UE001",
        "GetAllActorsOfClass",
        "Potentially expensive actor search",
        "This operation searches the world for matching actors. "
        "Repeated calls in frequently executed code may be expensive.",
        "Consider caching actor references or maintaining a registry."
    },

    Rule
    {
        "UE002",
        "LoadObject<",
        "Synchronous asset loading",
        "Synchronous loading may cause a hitch depending on the asset "
        "and the execution context.",
        "Consider asynchronous loading or preloading when appropriate."
    },

    Rule
    {
        "UE003",
        "StaticLoadObject(",
        "Synchronous object loading",
        "This operation may block while an object is loaded.",
        "Review whether asynchronous loading is suitable."
    }
};

}

std::vector<Finding> RuleEngine::analyze(
    const std::vector<SourceFile>& files
) const
{
    std::vector<Finding> findings;

    for (const auto& file : files)
    {
        for (std::size_t i = 0; i < file.lines.size(); ++i)
        {
            const auto& line = file.lines[i];

            for (const auto& rule : rules)
            {
                if (line.find(rule.pattern) == std::string::npos)
                    continue;

                Finding finding;

                finding.ruleID = rule.id;
                finding.severity = Severity::Warning;
                finding.file = file.path.string();
                finding.line = i + 1;

                finding.title = rule.title;
                finding.description = rule.description;
                finding.suggestion = rule.suggestion;

                findings.push_back(std::move(finding));
            }
        }
    }

    return findings;
}

}
