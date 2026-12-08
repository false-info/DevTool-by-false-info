#pragma once

#include "devtool/core/Types.h"
#include "devtool/scanner/Scanner.h"

#include <vector>

namespace devtool
{

class RuleEngine
{
public:

    std::vector<Finding> analyze(
        const std::vector<SourceFile>& files
    ) const;
};

}
