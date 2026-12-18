// ============================================================================
// Math.h — Заголовочный файл-обёртка для математической библиотеки
// ============================================================================
// Включает все математические заголовочные файлы движка.
// ============================================================================

#pragma once

#include "Vec2.h"
#include "Vec3.h"
#include "Vec4.h"
#include "Mat4.h"
#include "Color.h"
#include "Quaternion.h"

namespace Engine {

    // --- Утилиты математики ---
    namespace Math
    {
        // Константы
        static constexpr float PI       = 3.14159265358979323846f;
        static constexpr float DegToRad = PI / 180.0f;
        static constexpr float RadToDeg = 180.0f / PI;

        // Преобразование градусов в радианы
        inline float DegToRad(float degrees)
        {
            return degrees * DegToRad;
        }

        // Преобразование радиан в градусы
        inline float RadToDeg(float radians)
        {
            return radians * RadToDeg;
        }

        // Ограничение значения
        template<typename T>
        inline T Clamp(T value, T min, T max)
        {
            if (value < min) return min;
            if (value > max) return max;
            return value;
        }

        // Линейная интерполяция
        inline float Lerp(float a, float b, float t)
        {
            t = Clamp(t, 0.0f, 1.0f);
            return a + (b - a) * t;
        }

        // Интерполяция с ограничением
        inline float LerpClamp(float a, float b, float t)
        {
            return Lerp(a, b, Clamp(t, 0.0f, 1.0f));
        }

        // Абсолютное значение
        inline float Abs(float x) { return std::abs(x); }
        inline int   Abs(int x)   { return std::abs(x); }

        // Минимум / максимум
        inline float Min(float a, float b) { return (a < b) ? a : b; }
        inline float Max(float a, float b) { return (a > b) ? a : b; }

        // Перемешивание (hash)
        inline uint32 Hash(uint32 x)
        {
            x ^= x >> 16;
            x *= 0x45d9f3b;
            x ^= x >> 16;
            x *= 0x45d9f3b;
            x ^= x >> 16;
            return x;
        }

        // Случайное число в диапазоне [min, max)
        inline float Random(float min, float max)
        {
            return min + static_cast<float>(std::rand()) /
                       (static_cast<float>(RAND_MAX / (max - min)));
        }

        // Случайное целое в диапазоне [min, max]
        inline int RandomInt(int min, int max)
        {
            return min + std::rand() % (max - min + 1);
        }

        // Проверка на почти равенство (epsilon)
        inline bool AlmostEqual(float a, float b, float epsilon = 1e-6f)
        {
            return std::abs(a - b) < epsilon;
        }
    }

} // namespace Engine
