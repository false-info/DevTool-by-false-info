#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace devtool
{

struct SourceFile
{
    std::filesystem::path path;

    std::vector<std::string> lines;
};

class Scanner
{
public:

    std::vector<SourceFile> scan(
        const std::filesystem::path& directory
    ) const;

private:

    bool isSourceFile(
        const std::filesystem::path& path
    ) const;

    bool shouldSkip(
        const std::filesystem::path& path
    ) const;

    SourceFile readFile(
        const std::filesystem::path& path
    ) const;
};

}
