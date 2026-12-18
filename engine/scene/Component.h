// ============================================================================
// Component.h — Базовые компоненты
// ============================================================================
// Определяет базовые компоненты для системы сущностей.
// ============================================================================

#pragma once

#include "Entity.h"
#include "core/Core.h"
#include <string>

namespace Engine {

    // ========================================================================
    // Компонент тега
    // ========================================================================

    class TagComponent
    {
    public:
        std::string Tag = "Entity";
        std::string DisplayName = "";

        TagComponent() = default;
        explicit TagComponent(const std::string& tag) : Tag(tag) {}
    };

    // ========================================================================
    // Компонент трансформации
    // ========================================================================

    class TransformComponent
    {
    public:
        Vec3 Position = Vec3::Zero();
        Vec3 Rotation = Vec3::Zero(); // Euler в градусах
        Vec3 Scale = Vec3(1.0f, 1.0f, 1.0f);

        TransformComponent() = default;
        TransformComponent(const Vec3& pos, const Vec3& rot = Vec3::Zero(),
                           const Vec3& scl = Vec3(1.0f))
            : Position(pos), Rotation(rot), Scale(scl) {}

        // Получение матрицы трансформации
        Mat4 GetMatrix() const
        {
            Mat4 translation = Mat4::Translation(Position);
            Mat4 rotX = Mat4::RotationX(Math::DegToRad(Rotation.x));
            Mat4 rotY = Mat4::RotationY(Math::DegToRad(Rotation.y));
            Mat4 rotZ = Mat4::RotationZ(Math::DegToRad(Rotation.z));
            Mat4 rotation = rotZ * rotY * rotX;
            Mat4 scale = Mat4::Scale(Scale);

            return translation * rotation * scale;
        }

        // Получение forward-вектора
        Vec3 GetForward() const
        {
            float cy = std::cos(Math::DegToRad(Rotation.y));
            float sy = std::sin(Math::DegToRad(Rotation.y));
            float cp = std::cos(Math::DegToRad(Rotation.x));
            float sp = std::sin(Math::DegToRad(Rotation.x));
            return Vec3(-cy * cp, sy, -sy * cp).Normalized();
        }
    };

    // ========================================================================
    // Компонент спрайта
    // ========================================================================

    class SpriteComponent
    {
    public:
        uint32_t TextureID = 0;
        Color Tint = Color::White();
        float Rotation = 0.0f;
        Vec2 TileSize = Vec2(1.0f, 1.0f);
        Vec2 TileIndex = Vec2(0.0f, 0.0f);
        float Depth = 0.0f; // для сортировки

        SpriteComponent() = default;
        SpriteComponent(uint32_t texID, const Color& tint = Color::White())
            : TextureID(texID), Tint(tint) {}
    };

    // ========================================================================
    // Компонент камеры
    // ========================================================================

    class CameraComponent
    {
    public:
        bool MainCamera = false;
        float FOV = 45.0f;
        float NearPlane = 0.1f;
        float FarPlane = 1000.0f;
        bool Orthographic = false;
        float OrthoSize = 5.0f;
        float RenderPriority = 0;
        bool ClearEnabled = true;
        Color ClearColor = Color(0.1f, 0.1f, 0.1f, 1.0f);

        CameraComponent() = default;
    };

    // ========================================================================
    // Компонент скрипта
    // ========================================================================

    class ScriptComponent
    {
    public:
        std::string ClassName = "";
        void* Instance = nullptr;
        bool Enabled = true;

        ScriptComponent() = default;
        explicit ScriptComponent(const std::string& className)
            : ClassName(className) {}
    };

    // ========================================================================
    // Компонент частиц
    // ========================================================================

    class ParticleComponent
    {
    public:
        uint32_t TextureID = 0;
        Vec2 EmissionRate = Vec2(10.0f, 20.0f); // min-max particles/sec
        float Lifetime = 2.0f;
        Vec2 Velocity = Vec2(0.0f, 5.0f);
        float Spread = 0.5f; // radians
        Color StartColor = Color::White();
        Color EndColor = Color::Transparent();
        float Size = 0.1f;
        float SizeRange = 0.05f;
        bool Active = false;

        ParticleComponent() = default;
    };

    // ========================================================================
    // Компонент звука
    // ========================================================================

    class AudioSourceComponent
    {
    public:
        uint32_t SoundID = 0;
        bool Looping = false;
        float Volume = 1.0f;
        bool PlayOnAwake = true;

        AudioSourceComponent() = default;
    };

} // namespace Engine
