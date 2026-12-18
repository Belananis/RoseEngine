// ============================================================================
// Quaternion.h — Кватернион (повороты в 3D)
// ============================================================================
// Кватернионы используются вместо матриц вращения для:
//   - Slerp-интерполяции поворотов
//   - Избежания gimbal lock
//   - Компактного хранения (4 числа vs 9 для матрицы 3x3)
// ============================================================================

#pragma once

#include "Vec3.h"
#include "Mat4.h"
#include <cmath>
#include <iostream>

namespace Engine {

    class ROSE_API Quaternion
    {
    public:
        float x, y, z, w; // w — скалярная часть

        // Конструкторы
        Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
        Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

        // Из вектора углов Эйлера (Z-Y-X порядок)
        static Quaternion FromEuler(float pitch, float yaw, float roll)
        {
            float cy = std::cos(yaw * 0.5f);
            float sy = std::sin(yaw * 0.5f);
            float cp = std::cos(pitch * 0.5f);
            float sp = std::sin(pitch * 0.5f);
            float cr = std::cos(roll * 0.5f);
            float sr = std::sin(roll * 0.5f);

            return Quaternion(
                sr * cp * cy - cr * sp * sy,
                cr * sp * cy + sr * cp * sy,
                cr * cp * sy - sr * sp * cy,
                cr * cp * cy + sr * sp * sy
            );
        }

        // Из оси и угла поворота
        static Quaternion FromAxisAngle(const Vec3& axis, float angle)
        {
            Vec3 n = axis.Normalized();
            float halfAngle = angle * 0.5f;
            float sinHalf = std::sin(halfAngle);
            return Quaternion(
                n.x * sinHalf,
                n.y * sinHalf,
                n.z * sinHalf,
                std::cos(halfAngle)
            );
        }

        // Вращение вектора кватернионом
        Vec3 Rotate(const Vec3& v) const
        {
            Quaternion qv(v.x, v.y, v.z, 0.0f);
            Quaternion qConjugate(-x, -y, -z, w);
            Quaternion result = q * qv * qConjugate;
            return Vec3(result.x, result.y, result.z);
        }

        // Операторы
        Quaternion operator*(const Quaternion& q) const
        {
            return Quaternion(
                w*q.x + x*q.w + y*q.z - z*q.y,
                w*q.y - x*q.z + y*q.w + z*q.x,
                w*q.z + x*q.y - y*q.x + z*q.w,
                w*q.w - x*q.x - y*q.y - z*q.z
            );
        }

        Quaternion& operator*=(const Quaternion& q)
        {
            *this = *this * q;
            return *this;
        }

        Quaternion Conjugate() const
        {
            return Quaternion(-x, -y, -z, w);
        }

        Quaternion Inverted() const
        {
            float lenSq = x*x + y*y + z*z + w*w;
            ROSE_CORE_ASSERT(lenSq > 0.0f, "Cannot invert zero quaternion!");
            float invLen = 1.0f / lenSq;
            return Quaternion(-x*invLen, -y*invLen, -z*invLen, w*invLen);
        }

        // Нормализация
        Quaternion Normalized() const
        {
            float len = Length();
            ROSE_CORE_ASSERT(len > 0.0f, "Cannot normalize zero quaternion!");
            float invLen = 1.0f / len;
            return Quaternion(x*invLen, y*invLen, z*invLen, w*invLen);
        }

        float Length() const { return std::sqrt(x*x + y*y + z*z + w*w); }
        float LengthSq() const { return x*x + y*y + z*z + w*w; }

        // Сферическая линейная интерполяция (Slerp)
        static Quaternion Slerp(const Quaternion& a, const Quaternion& b, float t)
        {
            t = std::max(0.0f, std::min(1.0f, t));
            float cosTheta = a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w;

            bool reverse = false;
            if (cosTheta < 0.0f)
            {
                reverse = true;
                cosTheta = -cosTheta;
            }

            float x, y, z, w;
            if (cosTheta > 0.9995f)
            {
                // Ближайшие — используем линейную интерполяцию
                x = a.x + (b.x - a.x) * t;
                y = a.y + (b.y - a.y) * t;
                z = a.z + (b.z - a.z) * t;
                w = a.w + (b.w - a.w) * t;
            }
            else
            {
                float theta = std::acos(cosTheta);
                float sinTheta = std::sqrt(1.0f - cosTheta * cosTheta);
                float s0 = std::sin((1.0f - t) * theta) / sinTheta;
                float s1 = std::sin(t * theta) / sinTheta;

                if (reverse)
                    s1 = -s1;

                x = a.x * s0 + b.x * s1;
                y = a.y * s0 + b.y * s1;
                z = a.z * s0 + b.z * s1;
                w = a.w * s0 + b.w * s1;
            }

            return Quaternion(x, y, z, w).Normalized();
        }

        // Линейная интерполяция (быстрее, но менее точно)
        static Quaternion Lerp(const Quaternion& a, const Quaternion& b, float t)
        {
            t = std::max(0.0f, std::min(1.0f, t));
            return Quaternion(
                a.x + (b.x - a.x) * t,
                a.y + (b.y - a.y) * t,
                a.z + (b.z - a.z) * t,
                a.w + (b.w - a.w) * t
            ).Normalized();
        }

        // Преобразование в матрицу 4x4
        Mat4 ToMat4() const
        {
            Mat4 result = Mat4::Identity();

            float xx = x * x, yy = y * y, zz = z * z;
            float xy = x * y, xz = x * z, yz = y * z;
            float wx = w * x, wy = w * y, wz = w * z;

            result.m[0][0] = 1.0f - 2.0f * (yy + zz);
            result.m[0][1] = 2.0f * (xy + wz);
            result.m[0][2] = 2.0f * (xz - wy);

            result.m[1][0] = 2.0f * (xy - wz);
            result.m[1][1] = 1.0f - 2.0f * (xx + zz);
            result.m[1][2] = 2.0f * (yz + wx);

            result.m[2][0] = 2.0f * (xz + wy);
            result.m[2][1] = 2.0f * (yz - wx);
            result.m[2][2] = 1.0f - 2.0f * (xx + yy);

            return result;
        }

        // Получение углов Эйлера
        void ToEuler(float& pitch, float& yaw, float& roll) const
        {
            pitch = std::atan2(2.0f*(w*x + y*z), 1.0f - 2.0f*(x*x + y*y));
            yaw   = std::asin(2.0f*(w*y - z*x));
            roll  = std::atan2(2.0f*(w*z + x*y), 1.0f - 2.0f*(y*y + z*z));
        }

        // Статические значения
        static Quaternion Identity() { return Quaternion(0, 0, 0, 1); }

        // Вывод
        friend std::ostream& operator<<(std::ostream& os, const Quaternion& q)
        {
            os << "Quaternion(" << q.x << ", " << q.y << ", " << q.z << ", " << q.w << ")";
            return os;
        }
    };

} // namespace Engine
