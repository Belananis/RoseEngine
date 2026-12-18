// ============================================================================
// OrthographicCamera.h — Ортографическая камера (2D)
// ============================================================================
// Специализированная камера для 2D-игр.
// Поддержка зума, панорамирования и вращения.
// ============================================================================

#pragma once

#include "Camera.h"
#include "math/Vec2.h"

namespace Engine {

    struct ROSE_API OrthographicCameraConfig
    {
        Vec2 position    = Vec2(0.0f, 0.0f);
        float rotation   = 0.0f;    // в градусах
        float zoom       = 1.0f;
        float nearPlane  = -1.0f;
        float farPlane   = 1.0f;

        // Размеры видимой области
        float left   = -5.0f;
        float right  =  5.0f;
        float bottom = -5.0f;
        float top    =  5.0f;
    };

    class ROSE_API OrthographicCamera : public Camera
    {
    public:
        OrthographicCamera();
        explicit OrthographicCamera(const OrthographicCameraConfig& config);

        // Обновление матриц ортографической проекции
        void Update() override;

        // Панорамирование
        void Translate(const Vec2& translation);
        void MoveLeft(float amount);
        void MoveRight(float amount);
        void MoveUp(float amount);
        void MoveDown(float amount);

        // Вращение (только по Z)
        void Rotate(float angle);

        // Зум
        void SetZoom(float zoom);
        float GetZoom() const { return m_Zoom; }
        void Zoom(float delta);

        // Свойства
        const Vec2& GetPosition() const { return m_Position; }
        float GetRotation() const { return m_Rotation; }
        const Mat4& GetProjectionMatrix() const { return m_ProjectionMatrix; }
        const Mat4& GetViewMatrix() const { return m_ViewMatrix; }
        const Mat4& GetViewProjectionMatrix() const { return m_ViewProjectionMatrix; }

        // Получение размера видимой области
        float GetWidth()  const { return m_Right - m_Left; }
        float GetHeight() const { return m_Top - m_Bottom; }

        // Преобразование экранных координат в мировые
        Vec2 ScreenToWorld(const Vec2& screenPos, uint32_t screenWidth, uint32_t screenHeight) const;

    private:
        void RecalculateProjection();

        // Позиция и вращение
        Vec2  m_Position;
        float m_Rotation = 0.0f;
        float m_Zoom = 1.0f;

        // Границы видимой области
        float m_Left, m_Right, m_Bottom, m_Top;

        // Матрицы
        Mat4 m_ViewMatrix;
        Mat4 m_ProjectionMatrix;
        Mat4 m_ViewProjectionMatrix;

        // Конфигурация
        OrthographicCameraConfig m_Config;
    };

} // namespace Engine
