
#pragma once

namespace ZOS {
namespace Platform {

// CPU Architecture Detection

#if defined(__x86_64__) || defined(_M_X64)

inline constexpr const char* ARCH = "x86_64";

#elif defined(__aarch64__) || defined(_M_ARM64)

inline constexpr const char* ARCH = "ARM64";

#elif defined(__i386__) || defined(_M_IX86)

inline constexpr const char* ARCH = "x86";

#else

inline constexpr const char* ARCH = "Unknown";

#endif

// Operating System Detection

#if defined(_WIN32)

inline constexpr const char* OS = "Windows";

#elif defined(__linux__)

inline constexpr const char* OS = "Linux";

#elif defined(__APPLE__)

inline constexpr const char* OS = "Apple";

#else

inline constexpr const char* OS = "Unknown";

#endif

}
}
