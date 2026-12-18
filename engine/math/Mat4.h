// ============================================================================
// Mat4.h — Матрица 4x4 (трансформации)
// ============================================================================
// Основные операции:
//   - Перемещение (Translation)
//   - Масштабирование (Scale)
//   - Вращение по осям (Rotation X/Y/Z)
//   - Комбинирование трансформаций
//   - Прозрачность в OpenGL (row-major / column-major)
// ============================================================================

#pragma once

#include "Vec3.h"
#include "Vec4.h"
#include <cmath>
#include <iostream>
#include <cstring>

namespace Engine {

    class ROSE_API Mat4
    {
    public:
        float m[4][4];

        // Конструкторы
        Mat4()
        {
            std::memset(m, 0, sizeof(m));
        }

        explicit Mat4(float diagonal)
        {
            std::memset(m, 0, sizeof(m));
            m[0][0] = diagonal;
            m[1][1] = diagonal;
            m[2][2] = diagonal;
            m[3][3] = diagonal;
        }

        // Единичная матрица
        static Mat4 Identity()
        {
            Mat4 result;
            result.m[0][0] = 1.0f;
            result.m[1][1] = 1.0f;
            result.m[2][2] = 1.0f;
            result.m[3][3] = 1.0f;
            return result;
        }

        // Трансляция
        static Mat4 Translation(const Vec3& translation)
        {
            Mat4 result = Identity();
            result.m[0][3] = translation.x;
            result.m[1][3] = translation.y;
            result.m[2][3] = translation.z;
            return result;
        }

        // Масштабирование
        static Mat4 Scale(const Vec3& scale)
        {
            Mat4 result = Identity();
            result.m[0][0] = scale.x;
            result.m[1][1] = scale.y;
            result.m[2][2] = scale.z;
            return result;
        }

        // Вращение вокруг оси X
        static Mat4 RotationX(float radians)
        {
            Mat4 result = Identity();
            float c = std::cos(radians);
            float s = std::sin(radians);
            result.m[1][1] = c;
            result.m[1][2] = s;
            result.m[2][1] = -s;
            result.m[2][2] = c;
            return result;
        }

        // Вращение вокруг оси Y
        static Mat4 RotationY(float radians)
        {
            Mat4 result = Identity();
            float c = std::cos(radians);
            float s = std::sin(radians);
            result.m[0][0] = c;
            result.m[0][2] = -s;
            result.m[2][0] = s;
            result.m[2][2] = c;
            return result;
        }

        // Вращение вокруг оси Z
        static Mat4 RotationZ(float radians)
        {
            Mat4 result = Identity();
            float c = std::cos(radians);
            float s = std::sin(radians);
            result.m[0][0] = c;
            result.m[0][1] = s;
            result.m[1][0] = -s;
            result.m[1][1] = c;
            return result;
        }

        // Вращение по произвольной оси
        static Mat4 Rotation(const Vec3& axis, float radians)
        {
            float c = std::cos(radians);
            float s = std::sin(radians);
            float t = 1.0f - c;

            float x = axis.x, y = axis.y, z = axis.z;

            Mat4 result;
            result.m[0][0] = t*x*x + c;
            result.m[0][1] = t*x*y + s*z;
            result.m[0][2] = t*x*z - s*y;

            result.m[1][0] = t*x*y - s*z;
            result.m[1][1] = t*y*y + c;
            result.m[1][2] = t*y*z + s*x;

            result.m[2][0] = t*x*z + s*y;
            result.m[2][1] = t*y*z - s*x;
            result.m[2][2] = t*z*z + c;

            result.m[3][3] = 1.0f;
            return result;
        }

        // Операторы
        Mat4 operator*(const Mat4& other) const
        {
            Mat4 result;
            for (int i = 0; i < 4; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    result.m[i][j] = 0.0f;
                    for (int k = 0; k < 4; k++)
                    {
                        result.m[i][j] += m[k][j] * other.m[i][k];
                    }
                }
            }
            return result;
        }

        Mat4& operator*=(const Mat4& other)
        {
            *this = *this * other;
            return *this;
        }

        // Умножение на вектор
        Vec4 operator*(const Vec4& v) const
        {
            return Vec4(
                m[0][0]*v.x + m[1][0]*v.y + m[2][0]*v.z + m[3][0]*v.w,
                m[0][1]*v.x + m[1][1]*v.y + m[2][1]*v.z + m[3][1]*v.w,
                m[0][2]*v.x + m[1][2]*v.y + m[2][2]*v.z + m[3][2]*v.w,
                m[0][3]*v.x + m[1][3]*v.y + m[2][3]*v.z + m[3][3]*v.w
            );
        }

        // Умножение на Vec3 (w=1)
        Vec3 operator*(const Vec3& v) const
        {
            float w = m[0][3]*v.x + m[1][3]*v.y + m[2][3]*v.z + m[3][3];
            return Vec3(
                (m[0][0]*v.x + m[1][0]*v.y + m[2][0]*v.z + m[3][0]) / w,
                (m[0][1]*v.x + m[1][1]*v.y + m[2][1]*v.z + m[3][1]) / w,
                (m[0][2]*v.x + m[1][2]*v.y + m[2][2]*v.z + m[3][2]) / w
            );
        }

        // Транспонирование
        Mat4 Transposed() const
        {
            Mat4 result;
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++)
                    result.m[i][j] = m[j][i];
            return result;
        }

        // Determinant (упрощённый)
        float Determinant() const;

        // Обратная матрица
        Mat4 Inverted() const;

        // Данные для OpenGL
        const float* Data() const { return reinterpret_cast<const float*>(m); }

        // Вывод
        friend std::ostream& operator<<(std::ostream& os, const Mat4& mat)
        {
            os << "Mat4([\n";
            for (int i = 0; i < 4; i++)
            {
                os << "  [";
                for (int j = 0; j < 4; j++)
                {
                    os << mat.m[i][j];
                    if (j < 3) os << ", ";
                }
                os << "]\n";
            }
            os << "])";
            return os;
        }
    };

    // Глобальные операторы
    inline Mat4 operator*(float s, const Mat4& m) { return m * s; }

} // namespace Engine
