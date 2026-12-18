// ============================================================================
// Vec4.h — 4D вектор (кватернион / цвет RGBA)
// ============================================================================
// Используется как:
//   - Цвет в формате RGBA
//   - Homogeneous координаты (x, y, z, w)
//   - Базовый тип для Quaternion (через reinterpret)
// ============================================================================

#pragma once

#include "Vec3.h"
#include <cmath>
#include <iostream>

namespace Engine {

    class ROSE_API Vec4
    {
    public:
        float x, y, z, w;

        // Конструкторы
        Vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
        Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
        explicit Vec4(float v) : x(v), y(v), z(v), w(v) {}
        Vec4(const Vec3& v, float w) : x(v.x), y(v.y), z(v.z), w(w) {}

        // Операторы
        Vec4 operator+(const Vec4& v) const { return Vec4(x+v.x, y+v.y, z+v.z, w+v.w); }
        Vec4 operator-(const Vec4& v) const { return Vec4(x-v.x, y-v.y, z-v.z, w-v.w); }
        Vec4 operator*(float s)    const { return Vec4(x*s, y*s, z*s, w*s); }
        Vec4 operator/(float s)    const { ROSE_CORE_ASSERT(s != 0.0f, "Division by zero!"); return Vec4(x/s, y/s, z/s, w/s); }
        Vec4 operator-()           const { return Vec4(-x, -y, -z, -w); }

        Vec4& operator+=(const Vec4& v) { x += v.x; y += v.y; z += v.z; w += v.w; return *this; }
        Vec4& operator-=(const Vec4& v) { x -= v.x; y -= v.y; z -= v.z; w -= v.w; return *this; }
        Vec4& operator*=(float s)       { x *= s; y *= s; z *= s; w *= s; return *this; }

        // Сравнение
        bool operator==(const Vec4& v) const
        {
            return std::abs(x-v.x)<1e-6f && std::abs(y-v.y)<1e-6f &&
                   std::abs(z-v.z)<1e-6f && std::abs(w-v.w)<1e-6f;
        }
        bool operator!=(const Vec4& v) const { return !(*this == v); }

        // Доступ
        float& operator[](int i)
        {
            ROSE_CORE_ASSERT(i >= 0 && i < 4, "Index out of bounds!");
            return (&x)[i];
        }

        // Методы
        float Length()      const { return std::sqrt(x*x + y*y + z*z + w*w); }
        float LengthSq()    const { return x*x + y*y + z*z + w*w; }
        float Dot(const Vec4& v) const { return x*v.x + y*v.y + z*v.z + w*v.w; }

        Vec4 Normalized() const
        {
            float len = Length();
            ROSE_CORE_ASSERT(len > 0.0f, "Cannot normalize zero vector!");
            return Vec4(x/len, y/len, z/len, w/len);
        }

        // Получение 3D части
        Vec3 XYZ() const { return Vec3(x, y, z); }

        // Статические методы
        static Vec4 Zero() { return Vec4(0.0f); }
        static Vec4 One()  { return Vec4(1.0f); }
        static Vec4 Lerp(const Vec4& a, const Vec4& b, float t)
        {
            return a + (b - a) * t;
        }

        // Приведение к массиву
        operator float*()       { return &x; }
        operator const float*() const { return &x; }
    };

    // Глобальные операторы
    inline Vec4 operator*(float s, const Vec4& v) { return Vec4(v.x*s, v.y*s, v.z*s, v.w*s); }
    inline float Dot(const Vec4& a, const Vec4& b) { return a.Dot(b); }
    inline Vec4 Normalize(const Vec4& v) { return v.Normalized(); }

    // Вывод в поток
    inline std::ostream& operator<<(std::ostream& os, const Vec4& v)
    {
        os << "Vec4(" << v.x << ", " << v.y << ", " << v.z << ", " << v.w << ")";
        return os;
    }

} // namespace Engine
