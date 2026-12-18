// ============================================================================
// Vec3.h — 3D вектор
// ============================================================================
// Основной класс для 3D математики. Используется для:
//   - 3D позиций, направлений, нормалей
//   - Цветов (RGB)
//   - Векторов скорости, ускорения
// ============================================================================

#pragma once

#include "Vec2.h"
#include <cmath>
#include <iostream>

namespace Engine {

    class ROSE_API Vec3
    {
    public:
        float x, y, z;

        // Конструкторы
        Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
        explicit Vec3(float v) : x(v), y(v), z(v) {}
        Vec3(const Vec2& v, float z) : x(v.x), y(v.y), z(z) {}

        // Операторы
        Vec3 operator+(const Vec3& v) const { return Vec3(x + v.x, y + v.y, z + v.z); }
        Vec3 operator-(const Vec3& v) const { return Vec3(x - v.x, y - v.y, z - v.z); }
        Vec3 operator*(float s)    const { return Vec3(x * s, y * s, z * s); }
        Vec3 operator/(float s)    const { ROSE_CORE_ASSERT(s != 0.0f, "Division by zero!"); return Vec3(x / s, y / s, z / s); }
        Vec3 operator-()           const { return Vec3(-x, -y, -z); }

        Vec3& operator+=(const Vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
        Vec3& operator-=(const Vec3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
        Vec3& operator*=(float s)       { x *= s; y *= s; z *= s; return *this; }
        Vec3& operator/=(float s)       { ROSE_CORE_ASSERT(s != 0.0f, "Division by zero!"); x /= s; y /= s; z /= s; return *this; }

        // Сравнение
        bool operator==(const Vec3& v) const
        {
            return std::abs(x - v.x) < 1e-6f &&
                   std::abs(y - v.y) < 1e-6f &&
                   std::abs(z - v.z) < 1e-6f;
        }
        bool operator!=(const Vec3& v) const { return !(*this == v); }

        // Доступ по индексу
        float& operator[](int i)
        {
            ROSE_CORE_ASSERT(i >= 0 && i < 3, "Index out of bounds!");
            return (&x)[i];
        }
        const float& operator[](int i) const
        {
            ROSE_CORE_ASSERT(i >= 0 && i < 3, "Index out of bounds!");
            return (&x)[i];
        }

        // Методы
        float Length()      const { return std::sqrt(x * x + y * y + z * z); }
        float LengthSq()    const { return x * x + y * y + z * z; }
        float Dot(const Vec3& v) const { return x * v.x + y * v.y + z * v.z; }

        Vec3 Cross(const Vec3& v) const
        {
            return Vec3(
                y * v.z - z * v.y,
                z * v.x - x * v.z,
                x * v.y - y * v.x
            );
        }

        Vec3 Normalized() const
        {
            float len = Length();
            ROSE_CORE_ASSERT(len > 0.0f, "Cannot normalize zero vector!");
            return Vec3(x / len, y / len, z / len);
        }

        // Статические методы
        static Vec3 Zero() { return Vec3(0.0f, 0.0f, 0.0f); }
        static Vec3 One()  { return Vec3(1.0f, 1.0f, 1.0f); }
        static Vec3 Forward() { return Vec3(0.0f, 0.0f, -1.0f); }
        static Vec3 Backward() { return Vec3(0.0f, 0.0f, 1.0f); }
        static Vec3 Right()  { return Vec3(1.0f, 0.0f, 0.0f); }
        static Vec3 Left()   { return Vec3(-1.0f, 0.0f, 0.0f); }
        static Vec3 Up()     { return Vec3(0.0f, 1.0f, 0.0f); }
        static Vec3 Down()   { return Vec3(0.0f, -1.0f, 0.0f); }

        static Vec3 Lerp(const Vec3& a, const Vec3& b, float t)
        {
            return a + (b - a) * t;
        }

        static float Distance(const Vec3& a, const Vec3& b)
        {
            return (b - a).Length();
        }

        // Приведение к массиву
        operator float*()       { return &x; }
        operator const float*() const { return &x; }
    };

    // Глобальные операторы
    inline Vec3 operator*(float s, const Vec3& v) { return Vec3(v.x * s, v.y * s, v.z * s); }

    // Функции
    inline float Dot(const Vec3& a, const Vec3& b) { return a.Dot(b); }
    inline Vec3  Cross(const Vec3& a, const Vec3& b) { return a.Cross(b); }
    inline Vec3  Normalize(const Vec3& v) { return v.Normalized(); }

    // Вывод в поток
    inline std::ostream& operator<<(std::ostream& os, const Vec3& v)
    {
        os << "Vec3(" << v.x << ", " << v.y << ", " << v.z << ")";
        return os;
    }

    // --- 3D Bounding Box ---
    class ROSE_API BoundingBox3D
    {
    public:
        Vec3 center;
        Vec3 halfSize;

        BoundingBox3D() : center(0, 0, 0), halfSize(1, 1, 1) {}
        BoundingBox3D(const Vec3& c, const Vec3& hs) : center(c), halfSize(hs) {}

        Vec3 GetMin() const { return center - halfSize; }
        Vec3 GetMax() const { return center + halfSize; }

        bool Contains(const Vec3& point) const
        {
            return point.x >= center.x - halfSize.x && point.x <= center.x + halfSize.x &&
                   point.y >= center.y - halfSize.y && point.y <= center.y + halfSize.y &&
                   point.z >= center.z - halfSize.z && point.z <= center.z + halfSize.z;
        }

        bool Intersects(const BoundingBox3D& other) const
        {
            return std::abs(center.x - other.center.x) <= halfSize.x + other.halfSize.x &&
                   std::abs(center.y - other.center.y) <= halfSize.y + other.halfSize.y &&
                   std::abs(center.z - other.center.z) <= halfSize.z + other.halfSize.z;
        }
    };

} // namespace Engine
