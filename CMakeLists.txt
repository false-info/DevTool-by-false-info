cmake_minimum_required(VERSION 3.20)

project(DevTool
    VERSION 0.1.0
    DESCRIPTION "Cross-platform code analysis and performance toolkit"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(devtool

    src/main.cpp

    src/scanner/Scanner.cpp

    src/analysis/RuleEngine.cpp

    src/performance/Benchmark.cpp

    src/hardware/CPUInfo.cpp
    src/hardware/MemoryInfo.cpp

    src/simd/SIMDInfo.cpp

    src/report/Report.cpp
)

target_include_directories(devtool PRIVATE include)

if(MSVC)

    target_compile_options(devtool PRIVATE
        /W4
        /permissive-
    )

else()

    target_compile_options(devtool PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

endif()

include(CTest)

if(BUILD_TESTING)

    add_executable(devtool_tests

        tests/TestMain.cpp

        src/analysis/RuleEngine.cpp
        src/performance/Benchmark.cpp
    )

    target_include_directories(devtool_tests PRIVATE include)

    add_test(
        NAME DevToolTests
        COMMAND devtool_tests
    )

endif()
