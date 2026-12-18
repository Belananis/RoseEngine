// ============================================================================
// Core.h — Базовые макросы и определения движка
// ============================================================================
// Содержит:
//   - Макросы экспорта/импорта для DLL
//   - Базовые типы (uint8, int32, float и т.д.)
//   - Макросы assert и static_assert
//   - Определения платформ
// ============================================================================

#pragma once

// --- Определения платформ ---
#if defined(_WIN32) || defined(_WIN64)
    #define ROSE_PLATFORM_WINDOWS
#elif defined(__linux__)
    #define ROSE_PLATFORM_LINUX
#elif defined(__APPLE__)
    #define ROSE_PLATFORM_MACOS
#else
    #error "Неподдерживаемая платформа!"
#endif

// --- Определения компиляторов ---
#if defined(_MSC_VER)
    #define ROSE_COMPILER_MSVC
#elif defined(__GNUC__)
    #define ROSE_COMPILER_GCC
#elif defined(__clang__)
    #define ROSE_COMPILER_CLANG
#endif

// --- Макросы экспорта DLL ---
#ifdef ROSE_DLL
    #ifdef ROSE_BUILD_DLL
        #define ROSE_API __declspec(dllexport)
    #else
        #define ROSE_API __declspec(dllimport)
    #endif
#else
    #define ROSE_API
#endif

// --- Макросы для отключения копирования ---
#define ROSE_DISABLE_COPY(Class) \
    Class(const Class&) = delete; \
    Class& operator=(const Class&) = delete

// --- Макросы для отключения перемещения ---
#define ROSE_DISABLE_MOVE(Class) \
    Class(Class&&) = delete; \
    Class& operator=(Class&&) = delete

// --- Базовые типы ---
#include <cstdint>
#include <cstddef>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <functional>
#include <algorithm>
#include <chrono>
#include <thread>
#include <mutex>
#include <atomic>

namespace Engine {

    // --- Типы ---
    using uint8  = std::uint8_t;
    using uint16 = std::uint16_t;
    using uint32 = std::uint32_t;
    using uint64 = std::uint64_t;
    using int8   = std::int8_t;
    using int16  = std::int16_t;
    using int32  = std::int32_t;
    using int64  = std::int64_t;
    using float32 = float;
    using float64 = double;

    // --- Asserts ---
    #define ROSE_CORE_ASSERT(x, ...)   \
        if (!(x)) { CORE_ERROR(__VA_ARGS__); assert(x); }

    #define ROSE_ASSERT(x, ...)        \
        if (!(x)) { CORE_ERROR(__VA_ARGS__); assert(x); }

    // --- Static assert ---
    #define ROSE_STATIC_ASSERT(cond, msg) static_assert(cond, msg)

    // --- [[nodiscard]] ---
    #define ROSE_NODISCARD [[nodiscard]]

    // --- [[deprecated]] ---
    #define ROSE_DEPRECATED(msg) [[deprecated(msg)]]

    // --- Align ---
    #define ROSE_ALIGN(n) alignas(n)

    // --- Inline hint ---
    #define ROSE_INLINE inline

    // --- No inline hint ---
    #define ROSE_NOINLINE __declspec(noinline)

    // --- Branch hints (GCC/Clang) ---
    #if defined(ROSE_COMPILER_GCC) || defined(ROSE_COMPILER_CLANG)
        #define ROSE_LIKELY(x)   __builtin_expect(!!(x), 1)
        #define ROSE_UNLIKELY(x) __builtin_expect(!!(x), 0)
    #else
        #define ROSE_LIKELY(x)   (x)
        #define ROSE_UNLIKELY(x) (x)
    #endif

    // --- Unused parameter ---
    #define ROSE_UNUSED(x) ((void)(x))

    // --- Breakpoint ---
    #if defined(ROSE_COMPILER_MSVC)
        #define ROSE_BREAKPOINT() __debugbreak()
    #elif defined(ROSE_COMPILER_GCC) || defined(ROSE_COMPILER_CLANG)
        #define ROSE_BREAKPOINT() __builtin_trap()
    #endif

    // --- Enum class to underlying type ---
    template<typename E>
    constexpr typename std::underlying_type<E>::type
    EnumValue(E e) noexcept
    {
        return static_cast<typename std::underlying_type<E>::type>(e);
    }

    // --- Hash для enum ---
    template<typename T>
    struct EnumHash
    {
        std::size_t operator()(T e) const noexcept
        {
            return static_cast<std::size_t>(e);
        }
    };

} // namespace Engine
