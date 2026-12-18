// ============================================================================
// Camera.cpp — Реализация камеры
// ============================================================================
// Расчёт матриц вида и проекции.
// Управление позицией, вращением и движением камеры.
// ============================================================================

#include "Camera.h"
#include "math/Math.h"
#include <cmath>

namespace Engine {

    // ========================================================================
    // Конструктор
    // ========================================================================

    Camera::Camera()
        : m_Position(0.0f, 0.0f, 5.0f),
          m_Forward(0.0f, 0.0f, -1.0f),
          m_Up(0.0f, 1.0f, 0.0f),
          m_Right(1.0f, 0.0f, 0.0f)
    {
        Update();
    }

    Camera::Camera(const CameraConfig& config)
        : m_Config(config),
          m_Position(config.position),
          m_Forward((config.target - config.position).Normalized()),
          m_Up(0.0f, 1.0f, 0.0f)
    {
        m_Right = Cross(m_Forward, m_Up).Normalized();
        Update();
    }

    // ========================================================================
    // Обновление
    // ========================================================================

    void Camera::Update()
    {
        if (m_NeedUpdate)
        {
            UpdateMatrices();
            m_NeedUpdate = false;
        }
    }

    void Camera::UpdateMatrices()
    {
        // Matrix View
        m_ViewMatrix = Mat4::Identity();
        // TODO: полная реализация LookAt матрицы

        // Matrix Projection
        if (m_Config.orthographic)
        {
            float aspect = m_Config.aspectRatio;
            float top = m_Config.orthoSize;
            float bottom = -top;
            float right = top * aspect;
            float left = -right;

            // Ортографическая проекция
            float xRange = right - left;
            float yRange = top - bottom;
            float zRange = m_Config.farPlane - m_Config.nearPlane;

            m_ProjectionMatrix = Mat4(0.0f);
            m_ProjectionMatrix.m[0][0] = 2.0f / xRange;
            m_ProjectionMatrix.m[1][1] = 2.0f / yRange;
            m_ProjectionMatrix.m[2][2] = -2.0f / zRange;
            m_ProjectionMatrix.m[3][3] = 1.0f;
            m_ProjectionMatrix.m[3][0] = -(right + left) / xRange;
            m_ProjectionMatrix.m[3][1] = -(top + bottom) / yRange;
            m_ProjectionMatrix.m[3][2] = -(m_Config.farPlane + m_Config.nearPlane) / zRange;
        }
        else
        {
            // Перспективная проекция
            float fovRad = Math::DegToRad(m_Config.fov);
            float halfHeight = std::tan(fovRad * 0.5f) * m_Config.nearPlane;
            float halfWidth = halfHeight * m_Config.aspectRatio;

            m_ProjectionMatrix = Mat4(0.0f);
            m_ProjectionMatrix.m[0][0] = m_Config.nearPlane / halfWidth;
            m_ProjectionMatrix.m[1][1] = m_Config.nearPlane / halfHeight;
            m_ProjectionMatrix.m[2][2] = -(m_Config.farPlane + m_Config.nearPlane) /
                                         (m_Config.farPlane - m_Config.nearPlane);
            m_ProjectionMatrix.m[2][3] = -2.0f * m_Config.farPlane * m_Config.nearPlane /
                                         (m_Config.farPlane - m_Config.nearPlane);
            m_ProjectionMatrix.m[3][2] = -1.0f;
        }

        // View * Projection
        m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
    }

    // ========================================================================
    // Вращение
    // ========================================================================

    void Camera::Rotate(float pitch, float yaw)
    {
        // Вращение по Y (yaw) — горизонтальное
        Quaternion yawQuat = Quaternion::FromAxisAngle(Vec3::Up(), yaw);
        m_Forward = yawQuat.Rotate(m_Forward);

        // Вращение по X (pitch) — вертикальное
        Quaternion pitchQuat = Quaternion::FromAxisAngle(m_Right, pitch);
        m_Forward = pitchQuat.Rotate(m_Forward);

        // Пересчитываем right
        m_Right = Cross(m_Forward, Vec3::Up()).Normalized();

        m_NeedUpdate = true;
    }

    // ========================================================================
    // Движение
    // ========================================================================

    void Camera::Translate(const Vec3& translation)
    {
        m_Position += translation;
        m_NeedUpdate = true;
    }

    void Camera::MoveForward(float amount)
    {
        m_Position += m_Forward * amount;
        m_NeedUpdate = true;
    }

    void Camera::MoveRight(float amount)
    {
        m_Position += m_Right * amount;
        m_NeedUpdate = true;
    }

    void Camera::MoveUp(float amount)
    {
        m_Position += Vec3::Up() * amount;
        m_NeedUpdate = true;
    }

    // ========================================================================
    // Ортографический режим
    // ========================================================================

    void Camera::SetOrthographic(bool enabled)
    {
        m_Config.orthographic = enabled;
        m_NeedUpdate = true;
    }

    // ========================================================================
    // Ray casting
    // ========================================================================

    Vec3 Camera::ScreenToWorld(
        const Vec2& screenCoords,
        uint32_t screenWidth,
        uint32_t screenHeight
    ) const
    {
        // Нормализованные координаты устройства (-1 до 1)
        float ndcX = (2.0f * screenCoords.x / screenWidth) - 1.0f;
        float ndcY = 1.0f - (2.0f * screenCoords.y / screenHeight);

        // TODO: обратная проекция через inverse(viewProjection)
        return Vec3::Zero();
    }

} // namespace Engine
