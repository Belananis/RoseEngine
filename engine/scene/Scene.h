// ============================================================================
// Scene.h — Класс сцены (управление сущностями)
// ============================================================================
// Сцена — контейнер сущностей и их компонентов.
// Отвечает за:
//   - Создание/удаление сущностей
//   - Обновление и рендеринг сцены
//   - Поиск сущностей по тегу/типу
//   - Сериализацию сцены
// ============================================================================

#pragma once

#include "Entity.h"
#include "renderer/Renderer.h"
#include <unordered_map>
#include <vector>
#include <functional>
#include <memory>

namespace Engine {

    // --- Структура данных компонента ---
    template<typename T>
    struct ComponentData
    {
        std::unordered_map<EntityID, T> entities;
    };

    // --- Класс сцены ---
    class ROSE_API Scene
    {
    public:
        Scene();
        ~Scene();

        // --- Создание / Удаление сущностей ---
        Entity CreateEntity(const std::string& name = "");
        void DestroyEntity(Entity entity);
        void DestroyEntity(EntityID id);

        // --- Поиск сущностей ---
        Entity FindEntity(const std::string& name) const;
        Entity FindEntityByTag(const std::string& tag) const;
        std::vector<Entity> FindEntitiesByTag(const std::string& tag) const;

        // --- Получение всех сущностей ---
        std::vector<Entity> GetAllEntities() const;

        // --- Обновление и рендеринг ---
        void Update(float deltaTime);
        void Render(Renderer& renderer);

        // --- Обновление с обратным вызовом ---
        using UpdateCallback = std::function<void(Entity&, float)>;
        void OnUpdateEntity(UpdateCallback callback);

        // --- Сериализация ---
        std::string Serialize() const;
        bool Deserialize(const std::string& data);

        // --- Свойства сцены ---
        std::string GetName() const { return m_Name; }
        void SetName(const std::string& name) { m_Name = name; }

        // --- Callback-и жизненного цикла сцены ---
        using SceneInitCallback   = std::function<void()>;
        using SceneShutdownCallback = std::function<void()>;

        void OnInit(SceneInitCallback cb)       { m_OnInit = cb; }
        void OnShutdown(SceneShutdownCallback cb) { m_OnShutdown = cb; }

        void TriggerOnInit()    { if (m_OnInit) m_OnInit(); }
        void TriggerOnShutdown(){ if (m_OnShutdown) m_OnShutdown(); }

    private:
        // Генерация нового ID
        EntityID GenerateID();

        // Данные
        std::string m_Name = "DefaultScene";

        // Хранилище сущностей
        std::unordered_map<EntityID, Entity> m_Entities;
        EntityID m_NextID = 1;

        // Компоненты (хранятся в Scene, а не в Entity)
        ComponentData<TagComponent>      m_Tags;
        ComponentData<TransformComponent> m_Transforms;
        ComponentData<SpriteComponent>   m_Sprites;
        ComponentData<CameraComponent>   m_Cameras;
        ComponentData<ScriptComponent>   m_Scripts;

        // Callback-и
        UpdateCallback   m_UpdateCallback;
        SceneInitCallback   m_OnInit;
        SceneShutdownCallback m_OnShutdown;

        // Сортировка по глубине (для 2D рендеринга)
        std::vector<Entity> m_SortedEntities;
    };

} // namespace Engine
