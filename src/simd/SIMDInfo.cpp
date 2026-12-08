#include "devtool/simd/SIMDInfo.h"

#if defined(__x86_64__) || defined(__i386__) || \
    defined(_M_X64) || defined(_M_IX86)

#if defined(_MSC_VER)

#include <intrin.h>

#elif defined(__GNUC__) || defined(__clang__)

#include <cpuid.h>

#endif

#endif

namespace devtool
{

SIMDInfo SIMDDetector::detect() const
{
    SIMDInfo info;

#if defined(__x86_64__) || defined(__i386__) || \
    defined(_M_X64) || defined(_M_IX86)

#if defined(_MSC_VER)

    int registers[4]{};

    __cpuid(registers, 1);

    const bool sse2 = (registers[3] & (1 << 26)) != 0;
    const bool sse41 = (registers[2] & (1 << 19)) != 0;
    const bool sse42 = (registers[2] & (1 << 20)) != 0;
    const bool osxsave = (registers[2] & (1 << 27)) != 0;
    const bool avx = (registers[2] & (1 << 28)) != 0;

    if (sse2)
        info.supportedFeatures.push_back("SSE2");

    if (sse41)
        info.supportedFeatures.push_back("SSE4.1");

    if (sse42)
        info.supportedFeatures.push_back("SSE4.2");

    bool avxState = false;
    bool avx512State = false;

    if (osxsave)
    {
        const unsigned long long xcr0 = _xgetbv(0);

        avxState = (xcr0 & 0x6) == 0x6;
        avx512State = (xcr0 & 0xE6) == 0xE6;
    }

    if (avx && avxState)
    {
        info.supportedFeatures.push_back("AVX");

        __cpuidex(registers, 7, 0);

        const bool avx2 = (registers[1] & (1 << 5)) != 0;
        const bool avx512f = (registers[1] & (1u << 16)) != 0;

        if (avx2)
            info.supportedFeatures.push_back("AVX2");

        if (avx512f && avx512State)
            info.supportedFeatures.push_back("AVX-512F");
    }

#elif defined(__GNUC__) || defined(__clang__)

    unsigned int eax = 0;
    unsigned int ebx = 0;
    unsigned int ecx = 0;
    unsigned int edx = 0;

    if (__get_cpuid(1, &eax, &ebx, &ecx, &edx))
    {
        if (edx & bit_SSE2)
            info.supportedFeatures.push_back("SSE2");

        if (ecx & bit_SSE4_1)
            info.supportedFeatures.push_back("SSE4.1");

        if (ecx & bit_SSE4_2)
            info.supportedFeatures.push_back("SSE4.2");

        const bool avxCpu = (ecx & bit_AVX) != 0;
        const bool osxsave = (ecx & bit_OSXSAVE) != 0;

        bool avxState = false;
        bool avx512State = false;

        if (osxsave)
        {
            unsigned int xcrLow = 0;
            unsigned int xcrHigh = 0;

            __asm__ volatile(
                "xgetbv"
                : "=a"(xcrLow), "=d"(xcrHigh)
                : "c"(0)
            );

            const unsigned long long xcr0 =
                (static_cast<unsigned long long>(xcrHigh) << 32) |
                xcrLow;

            avxState = (xcr0 & 0x6) == 0x6;
            avx512State = (xcr0 & 0xE6) == 0xE6;
        }

        if (avxCpu && avxState)
        {
            info.supportedFeatures.push_back("AVX");

            if (__get_cpuid_count(7, 0, &eax, &ebx, &ecx, &edx))
            {
                if (ebx & bit_AVX2)
                    info.supportedFeatures.push_back("AVX2");

                if ((ebx & bit_AVX512F) && avx512State)
                    info.supportedFeatures.push_back("AVX-512F");
            }
        }
    }

#endif

#elif defined(__aarch64__) || defined(_M_ARM64)

    info.supportedFeatures.push_back("ARM64");

#if defined(__linux__)

    // ARM feature detection through OS facilities will be added
    // in the platform-specific hardware backend.

#endif

#endif

    return info;
}

}
