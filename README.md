# DevTool by false-info

Cross-platform C++20 Code Analysis and Performance Toolkit.

## Features

- Multi-language source scanner
- C++ performance analysis rules
- CPU architecture detection
- SIMD feature detection
- Execution-time benchmarking
- System memory information
- JSON reports
- Windows and Linux support

## Requirements

- C++20 compiler
- CMake 3.20+

## Build

Linux:

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j

Windows:

    cmake -S . -B build
    cmake --build build --config Release

## Usage

Analyze project:

    ./build/devtool ./MyProject

Hardware:

    ./build/devtool --hardware

Benchmark:

    ./build/devtool --benchmark

Tests:

    ctest --test-dir build --output-on-failure

## License

Copyright (c) false-info.
