#include <vector>

void ExampleFunction()
{
    std::vector<int> values;

    for (int i = 0; i < 1000; ++i)
    {
        values.push_back(i);
    }

    // Unreal-style example patterns:
    // GetAllActorsOfClass();
    // LoadObject<SomeAsset>();
}
