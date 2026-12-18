// ============================================================================
// Color.h — Цвет (RGBA)
// ============================================================================
// Класс для работы с цветами в формате RGBA.
// Содержит предопределённые цвета и утилиты для конвертации.
// ============================================================================

#pragma once

#include "Vec4.h"
#include <cmath>

namespace Engine {

    class ROSE_API Color : public Vec4
    {
    public:
        using Vec4::Vec4; // Наследуем конструкторы Vec4

        // --- Предопределённые цвета ---
        static Color White()      { return Color(1.0f, 1.0f, 1.0f, 1.0f); }
        static Color Black()      { return Color(0.0f, 0.0f, 0.0f, 1.0f); }
        static Color Red()        { return Color(1.0f, 0.0f, 0.0f, 1.0f); }
        static Color Green()      { return Color(0.0f, 1.0f, 0.0f, 1.0f); }
        static Color Blue()       { return Color(0.0f, 0.0f, 1.0f, 1.0f); }
        static Color Yellow()     { return Color(1.0f, 1.0f, 0.0f, 1.0f); }
        static Color Cyan()       { return Color(0.0f, 1.0f, 1.0f, 1.0f); }
        static Color Magenta()    { return Color(1.0f, 0.0f, 1.0f, 1.0f); }
        static Color Orange()     { return Color(1.0f, 0.65f, 0.0f, 1.0f); }
        static Color Gray()       { return Color(0.5f, 0.5f, 0.5f, 1.0f); }
        static Color Transparent() { return Color(1.0f, 1.0f, 1.0f, 0.0f); }

        // --- Методы работы с цветом ---

        // Умножение на скаляр (яркость)
        Color Brightness(float brightness) const
        {
            return Color(
                x * brightness,
                y * brightness,
                z * brightness,
                w
            );
        }

        // Инверсия цвета
        Color Inverted() const
        {
            return Color(1.0f - x, 1.0f - y, 1.0f - z, w);
        }

        // Линейная интерполяция между цветами
        static Color Lerp(const Color& a, const Color& b, float t)
        {
            t = std::max(0.0f, std::min(1.0f, t));
            return Color(
                a.x + (b.x - a.x) * t,
                a.y + (b.y - a.y) * t,
                a.z + (b.z - a.z) * t,
                a.w + (b.w - a.w) * t
            );
        }

        // Сложение цветов (аддитивное смешивание)
        Color Add(const Color& other) const
        {
            return Color(
                std::min(1.0f, x + other.x),
                std::min(1.0f, y + other.y),
                std::min(1.0f, z + other.z),
                w
            );
        }

        // Умножение цветов (умножение каналов)
        Color Multiply(const Color& other) const
        {
            return Color(
                x * other.x,
                y * other.y,
                z * other.z,
                w
            );
        }

        // Преобразование в HDR (0-255)
        struct RGBA
        {
            uint8_t r, g, b, a;
        };

        RGBA ToRGBA() const
        {
            return RGBA{
                static_cast<uint8_t>(std::round(x * 255.0f)),
                static_cast<uint8_t>(std::round(y * 255.0f)),
                static_cast<uint8_t>(std::round(z * 255.0f)),
                static_cast<uint8_t>(std::round(w * 255.0f))
            };
        }

        // Создание из RGBA (0-255)
        static Color FromRGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
        {
            return Color(
                r / 255.0f,
                g / 255.0f,
                b / 255.0f,
                a / 255.0f
            );
        }

        // Преобразование в строку
        std::string ToString() const
        {
            RGBA rgba = ToRGBA();
            return "Color(" +
                std::to_string(rgba.r) + ", " +
                std::to_string(rgba.g) + ", " +
                std::to_string(rgba.b) + ", " +
                std::to_string(rgba.a) + ")";
        }
    };

} // namespace Engine
