// ============================================================================
// Entity.h — Сущность (handle/component storage)
// ============================================================================
// Entity — lightweight handle к компонентному хранилищу сцены.
// Не содержит данных, а лишь идентификатор и ссылку на менеджер сцены.
// ============================================================================

#pragma once

#include "Core.h"
#include <string>
#include <cstdint>

namespace Engine {

    class Scene;

    // --- Тип идентификатора сущности ---
    using EntityID = uint32_t;
    static const EntityID InvalidEntityID = 0xFFFFFFFF;

    // --- Класс сущности ---
    class ROSE_API Entity
    {
    public:
        Entity();
        Entity(Scene* scene, EntityID id);
        ~Entity() = default;

        // Проверка валидности
        bool IsValid() const;
        bool operator==(const Entity& other) const;
        bool operator!=(const Entity& other) const;
        bool operator<(const Entity& other) const;

        // Получение ID
        EntityID GetID() const { return m_ID; }

        // Имя сущности
        std::string GetName() const;
        void SetName(const std::string& name);

        // Проверка тега
        bool HasTag(const std::string& tag) const;
        void SetTag(const std::string& tag);
        std::string GetTag() const;

        // Активна ли сущность
        bool IsEnabled() const;
        void SetEnabled(bool enabled);

        // Добавление/удаление компонентов
        template<typename T, typename... Args>
        T& AddComponent(Args&&... args);

        template<typename T>
        void RemoveComponent();

        template<typename T>
        T& GetComponent();

        template<typename T>
        bool HasComponent() const;

        // Доступ к сцене
        Scene* GetScene() const { return m_Scene; }

        // Преобразование в userdata для ImGui/Editor
        void* GetUserData() const;
        void SetUserData(void* userData);

    private:
        friend class Scene;

        Scene*   m_Scene;
        EntityID m_ID;
        void*    m_UserData;
    };

    // ========================================================================
    // Шаблоны компонентов (реализация в .cpp)
    // ========================================================================

    // --- Компонент тега ---
    struct TagComponent
    {
        std::string Tag = "Entity";
    };

    // --- Компонент трансформации ---
    struct TransformComponent
    {
        Vec3 Position = Vec3::Zero();
        Vec3 Rotation = Vec3::Zero(); // Euler angles в градусах
        Vec3 Scale = Vec3(1.0f, 1.0f, 1.0f);

        // Получение матрицы трансформации
        Mat4 GetMatrix() const;
    };

    // --- Компонент спрайта (2D) ---
    struct SpriteComponent
    {
        uint32_t TextureID = 0;
        Color Tint = Color::White();
        float Rotation = 0.0f; // в градусах
        Vec2 TileSize = Vec2(1.0f, 1.0f); // для тайловых текстур
        Vec2 TileIndex = Vec2(0.0f, 0.0f);
    };

    // --- Компонент камеры ---
    struct CameraComponent
    {
        bool MainCamera = false;
        float FOV = 45.0f;
        float NearPlane = 0.1f;
        float FarPlane = 1000.0f;
        bool Orthographic = false;
        float OrthoSize = 5.0f;
    };

    // --- Компонент скрипта ---
    struct ScriptComponent
    {
        std::string ClassName = "";
        void* Instance = nullptr;
        bool Enabled = true;
    };

} // namespace Engine

// Хэш для Entity (используется в unordered_map)
namespace std {
    template<>
    struct hash<Engine::Entity>
    {
        std::size_t operator()(const Engine::Entity& e) const
        {
            return std::hash<Engine::EntityID>()(e.GetID());
        }
    };
}
