// ============================================================================
// OrthographicCamera.cpp — Реализация 2D камеры
// ============================================================================

#include "OrthographicCamera.h"
#include "math/Math.h"
#include <cmath>

namespace Engine {

    // ========================================================================
    // Конструктор
    // ========================================================================

    OrthographicCamera::OrthographicCamera()
        : m_Position(0.0f, 0.0f),
          m_Left(-5.0f), m_Right(5.0f),
          m_Bottom(-5.0f), m_Top(5.0f)
    {
        RecalculateProjection();
    }

    OrthographicCamera::OrthographicCamera(const OrthographicCameraConfig& config)
        : m_Position(config.position),
          m_Rotation(config.rotation),
          m_Zoom(config.zoom),
          m_Left(config.left), m_Right(config.right),
          m_Bottom(config.bottom), m_Top(config.top),
          m_Config(config)
    {
        RecalculateProjection();
    }

    // ========================================================================
    // Обновление
    // ========================================================================

    void OrthographicCamera::Update()
    {
        // View матрица (трансляция + вращение)
        Mat4 translation = Mat4::Translation(Vec3(m_Position.x, m_Position.y, 0.0f));
        Mat4 rotation = Mat4::RotationZ(Math::DegToRad(m_Rotation));

        m_ViewMatrix = rotation * translation;
        m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
    }

    void OrthographicCamera::RecalculateProjection()
    {
        float aspect = (m_Right - m_Left) / (m_Top - m_Bottom);
        float size = m_Zoom * 5.0f;

        m_Left   = -size * aspect;
        m_Right  =  size * aspect;
        m_Bottom = -size;
        m_Top    =  size;

        m_ProjectionMatrix = Mat4::Translation(Vec3(-m_Position.x, -m_Position.y, 0.0f)) *
                             Mat4::Scale(Vec3(1.0f / (m_Right - m_Left),
                                              1.0f / (m_Top - m_Bottom), 1.0f));
    }

    // ========================================================================
    // Панорамирование
    // ========================================================================

    void OrthographicCamera::Translate(const Vec2& translation)
    {
        m_Position += translation;
    }

    void OrthographicCamera::MoveLeft(float amount)
    {
        m_Position.x -= amount;
    }

    void OrthographicCamera::MoveRight(float amount)
    {
        m_Position.x += amount;
    }

    void OrthographicCamera::MoveUp(float amount)
    {
        m_Position.y += amount;
    }

    void OrthographicCamera::MoveDown(float amount)
    {
        m_Position.y -= amount;
    }

    // ========================================================================
    // Вращение
    // ========================================================================

    void OrthographicCamera::Rotate(float angle)
    {
        m_Rotation += angle;
        if (m_Rotation > 360.0f) m_Rotation -= 360.0f;
        if (m_Rotation < 0.0f)   m_Rotation += 360.0f;
    }

    // ========================================================================
    // Зум
    // ========================================================================

    void OrthographicCamera::SetZoom(float zoom)
    {
        m_Zoom = Math::Clamp(zoom, 0.1f, 10.0f);
        RecalculateProjection();
    }

    void OrthographicCamera::Zoom(float delta)
    {
        m_Zoom *= (1.0f - delta);
        m_Zoom = Math::Clamp(m_Zoom, 0.1f, 10.0f);
        RecalculateProjection();
    }

    // ========================================================================
    // ScreenToWorld
    // ========================================================================

    Vec2 OrthographicCamera::ScreenToWorld(
        const Vec2& screenPos,
        uint32_t screenWidth,
        uint32_t screenHeight
    ) const
    {
        // Нормализация координат экрана (-1 до 1)
        float ndcX = (2.0f * screenPos.x / screenWidth) - 1.0f;
        float ndcY = 1.0f - (2.0f * screenPos.y / screenHeight);

        // Преобразование в мировые координаты
        float worldX = m_Left + (m_Right - m_Left) * (ndcX * 0.5f + 0.5f);
        float worldY = m_Bottom + (m_Top - m_Bottom) * (ndcY * 0.5f + 0.5f);

        return Vec2(worldX, worldY);
    }

} // namespace Engine
