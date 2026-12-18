// ============================================================================
// Camera.h — Камера (позиция, FOV, проекция)
// ============================================================================
// Перспективная камера с управлением:
//   - Позиция и направление взгляда
//   - FOV, Near/Far clipping planes
//   - Матрицы вида и проекции
//   - Ортографический режим
// ============================================================================

#pragma once

#include "math/Vec3.h"
#include "math/Mat4.h"
#include "math/Quaternion.h"

namespace Engine {

    // --- Структура параметров камеры ---
    struct CameraConfig
    {
        Vec3 position    = Vec3(0.0f, 0.0f, 5.0f);
        Vec3 target      = Vec3(0.0f, 0.0f, 0.0f);
        float fov        = 45.0f;    // в градусах
        float nearPlane  = 0.1f;
        float farPlane   = 1000.0f;
        float aspectRatio = 16.0f / 9.0f;
        bool  orthographic = false;
        float orthoSize  = 5.0f;
    };

    // --- Класс камеры ---
    class ROSE_API Camera
    {
    public:
        Camera();
        explicit Camera(const CameraConfig& config);

        // Обновление матриц
        void Update();

        // Получение матриц
        const Mat4& GetViewMatrix()    const { return m_ViewMatrix; }
        const Mat4& GetProjectionMatrix() const { return m_ProjectionMatrix; }
        const Mat4& GetViewProjectionMatrix() const { return m_ViewProjectionMatrix; }

        // Позиция и направление
        const Vec3& GetPosition()    const { return m_Position; }
        void SetPosition(const Vec3& pos) { m_Position = pos; m_NeedUpdate = true; }

        // Направление взгляда
        const Vec3& GetForward()     const { return m_Forward; }
        void SetForward(const Vec3& dir) { m_Forward = dir.Normalized(); m_NeedUpdate = true; }

        // Верхнее направление
        const Vec3& GetUp()          const { return m_Up; }
        void SetUp(const Vec3& up)   { m_Up = up.Normalized(); m_NeedUpdate = true; }

        // Свойства
        float GetFOV()           const { return m_Config.fov; }
        void SetFOV(float fov)   { m_Config.fov = fov; m_NeedUpdate = true; }

        float GetNearPlane()     const { return m_Config.nearPlane; }
        void SetNearPlane(float near) { m_Config.nearPlane = near; m_NeedUpdate = true; }

        float GetFarPlane()      const { return m_Config.farPlane; }
        void SetFarPlane(float far)   { m_Config.farPlane = far; m_NeedUpdate = true; }

        float GetAspectRatio()   const { return m_Config.aspectRatio; }
        void SetAspectRatio(float aspect) { m_Config.aspectRatio = aspect; m_NeedUpdate = true; }

        // Вращение камеры (Euler angles)
        void Rotate(float pitch, float yaw);

        // Движение камеры
        void Translate(const Vec3& translation);
        void MoveForward(float amount);
        void MoveRight(float amount);
        void MoveUp(float amount);

        // Ортографический режим
        void SetOrthographic(bool enabled);
        bool IsOrthographic() const { return m_Config.orthographic; }

        // Ray casting из экрана в мир
        Vec3 ScreenToWorld(const Vec2& screenCoords, uint32_t screenWidth, uint32_t screenHeight) const;

    private:
        void UpdateMatrices();

        // Конфигурация
        CameraConfig m_Config;

        // Состояние
        Vec3 m_Position;
        Vec3 m_Forward;
        Vec3 m_Up;
        Vec3 m_Right;

        // Матрицы
        Mat4 m_ViewMatrix;
        Mat4 m_ProjectionMatrix;
        Mat4 m_ViewProjectionMatrix;

        // Флаг обновления
        bool m_NeedUpdate = true;
    };

} // namespace Engine
