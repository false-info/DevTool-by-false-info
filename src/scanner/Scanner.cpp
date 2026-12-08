#include "devtool/scanner/Scanner.h"

#include <fstream>
#include <stdexcept>

namespace devtool
{

bool Scanner::isSourceFile(
    const std::filesystem::path& path
) const
{
    const auto ext = path.extension().string();

    static const std::vector<std::string> extensions =
    {
        ".h",
        ".hpp",
        ".hh",
        ".hxx",
        ".c",
        ".cc",
        ".cpp",
        ".cxx",
        ".rs",
        ".py",
        ".cs",
        ".java",
        ".js",
        ".ts",
        ".go",
        ".swift",
        ".kt"
    };

    for (const auto& extension : extensions)
    {
        if (ext == extension)
            return true;
    }

    return false;
}

bool Scanner::shouldSkip(
    const std::filesystem::path& path
) const
{
    const auto name = path.filename().string();

    static const std::vector<std::string> ignored =
    {
        ".git",
        "build",
        "Binaries",
        "Intermediate",
        "DerivedDataCache",
        "ThirdParty",
        "node_modules",
        "__pycache__",
        "target",
        ".venv"
    };

    for (const auto& directory : ignored)
    {
        if (name == directory)
            return true;
    }

    return false;
}

SourceFile Scanner::readFile(
    const std::filesystem::path& path
) const
{
    SourceFile result;

    result.path = path;

    std::ifstream file(path);

    if (!file)
        return result;

    std::string line;

    while (std::getline(file, line))
    {
        result.lines.push_back(line);
    }

    return result;
}

std::vector<SourceFile> Scanner::scan(
    const std::filesystem::path& directory
) const
{
    if (!std::filesystem::exists(directory))
        throw std::runtime_error("Directory does not exist.");

    if (!std::filesystem::is_directory(directory))
        throw std::runtime_error("Path is not a directory.");

    std::vector<SourceFile> files;

    const auto options =
        std::filesystem::directory_options::skip_permission_denied;

    for (
        std::filesystem::recursive_directory_iterator it(directory, options), end;
        it != end;
        ++it
    )
    {
        if (it->is_symlink())
        {
            if (it->is_directory())
                it.disable_recursion_pending();

            continue;
        }

        if (it->is_directory() && shouldSkip(it->path()))
        {
            it.disable_recursion_pending();
            continue;
        }

        if (it->is_regular_file() && isSourceFile(it->path()))
        {
            auto source = readFile(it->path());

            if (!source.lines.empty())
                files.push_back(std::move(source));
        }
    }

    return files;
}

}
