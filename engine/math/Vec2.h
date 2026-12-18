// ============================================================================
// Vec2.h — 2D вектор
// ============================================================================
// Базовый класс для 2D математики. Используется для:
//   - 2D координат, позиций, размеров
//   - 2D нормалей, направлений
//   - UV-координат текстур
// ============================================================================

#pragma once

#include "Core.h"
#include <cmath>
#include <iostream>

namespace Engine {

    class ROSE_API Vec2
    {
    public:
        float x, y;

        // Конструкторы
        Vec2() : x(0.0f), y(0.0f) {}
        Vec2(float x, float y) : x(x), y(y) {}
        explicit Vec2(float v) : x(v), y(v) {}

        // Операторы
        Vec2 operator+(const Vec2& v) const { return Vec2(x + v.x, y + v.y); }
        Vec2 operator-(const Vec2& v) const { return Vec2(x - v.x, y - v.y); }
        Vec2 operator*(float s)    const { return Vec2(x * s, y * s); }
        Vec2 operator/(float s)    const { ROSE_CORE_ASSERT(s != 0.0f, "Division by zero!"); return Vec2(x / s, y / s); }
        Vec2 operator-()           const { return Vec2(-x, -y); }

        Vec2& operator+=(const Vec2& v) { x += v.x; y += v.y; return *this; }
        Vec2& operator-=(const Vec2& v) { x -= v.x; y -= v.y; return *this; }
        Vec2& operator*=(float s)       { x *= s; y *= s; return *this; }
        Vec2& operator/=(float s)       { ROSE_CORE_ASSERT(s != 0.0f, "Division by zero!"); x /= s; y /= s; return *this; }

        // Сравнение
        bool operator==(const Vec2& v) const { return x == v.x && y == v.y; }
        bool operator!=(const Vec2& v) const { return !(*this == v); }

        // Методы
        float Length()      const { return std::sqrt(x * x + y * y); }
        float LengthSq()    const { return x * x + y * y; }
        float Dot(const Vec2& v) const { return x * v.x + y * v.y; }
        Vec2  Normalized()  const
        {
            float len = Length();
            ROSE_CORE_ASSERT(len > 0.0f, "Cannot normalize zero vector!");
            return Vec2(x / len, y / len);
        }

        // Статические методы
        static Vec2 Zero() { return Vec2(0.0f, 0.0f); }
        static Vec2 One()  { return Vec2(1.0f, 1.0f); }
        static Vec2 Right()  { return Vec2(1.0f, 0.0f); }
        static Vec2 Up()     { return Vec2(0.0f, 1.0f); }
        static Vec2 Down()   { return Vec2(0.0f, -1.0f); }
        static Vec2 Left()   { return Vec2(-1.0f, 0.0f); }

        static Vec2 Lerp(const Vec2& a, const Vec2& b, float t)
        {
            return a + (b - a) * t;
        }

        static float Distance(const Vec2& a, const Vec2& b)
        {
            return (b - a).Length();
        }

        // Приведение к массиву
        operator float*()       { return &x; }
        operator const float*() const { return &x; }
    };

    // Глобальные операторы
    inline Vec2 operator*(float s, const Vec2& v) { return Vec2(v.x * s, v.y * s); }

    // Вывод в поток
    inline std::ostream& operator<<(std::ostream& os, const Vec2& v)
    {
        os << "Vec2(" << v.x << ", " << v.y << ")";
        return os;
    }

    // --- 2D Bounding Box ---
    class ROSE_API BoundingBox2D
    {
    public:
        Vec2 position;
        Vec2 size;

        BoundingBox2D() : position(0, 0), size(1, 1) {}
        BoundingBox2D(const Vec2& pos, const Vec2& sz) : position(pos), size(sz) {}

        Vec2 GetCenter() const { return position + size * 0.5f; }
        Vec2 GetMin()    const { return position; }
        Vec2 GetMax()    const { return position + size; }

        bool Contains(const Vec2& point) const
        {
            return point.x >= position.x && point.x <= position.x + size.x &&
                   point.y >= position.y && point.y <= position.y + size.y;
        }

        bool Intersects(const BoundingBox2D& other) const
        {
            return position.x < other.position.x + other.size.x &&
                   position.x + size.x > other.position.x &&
                   position.y < other.position.y + other.size.y &&
                   position.y + size.y > other.position.y;
        }
    };

} // namespace Engine
