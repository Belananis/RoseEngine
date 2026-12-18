// ============================================================================
// Scene.cpp — Реализация сцены
// ============================================================================
// Управление жизненным циклом сущностей, их компонентов.
// Обновление и рендеринг сцены.
// ============================================================================

#include "Scene.h"
#include "core/Log.h"
#include <iostream>
#include <algorithm>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace Engine {

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    Scene::Scene()
    {
        CORE_INFO("Создание сцены: {0}", m_Name);
        TriggerOnInit();
    }

    Scene::~Scene()
    {
        CORE_INFO("Уничтожение сцены: {0}", m_Name);
        TriggerOnShutdown();

        // Очистка всех сущностей
        m_Entities.clear();
        m_Tags.entities.clear();
        m_Transforms.entities.clear();
        m_Sprites.entities.clear();
        m_Cameras.entities.clear();
        m_Scripts.entities.clear();
    }

    // ========================================================================
    // Создание / Удаление сущностей
    // ========================================================================

    Entity Scene::CreateEntity(const std::string& name)
    {
        EntityID id = GenerateID();
        Entity entity(this, id);

        m_Entities[id] = entity;

        // Создаём компоненты по умолчанию
        TagComponent tag;
        tag.Tag = name.empty() ? "Entity" : name;
        m_Tags.entities[id] = tag;

        TransformComponent transform;
        m_Transforms.entities[id] = transform;

        CORE_INFO("Сущность создана: ID={0}, Name='{1}'", id, tag.Tag);
        return entity;
    }

    void Scene::DestroyEntity(Entity entity)
    {
        if (!entity.IsValid())
            return;

        EntityID id = entity.GetID();
        CORE_INFO("Удаление сущности: ID={0}", id);

        // Удаляем компоненты
        m_Tags.entities.erase(id);
        m_Transforms.entities.erase(id);
        m_Sprites.entities.erase(id);
        m_Cameras.entities.erase(id);
        m_Scripts.entities.erase(id);

        // Удаляем сущность
        m_Entities.erase(id);
    }

    void Scene::DestroyEntity(EntityID id)
    {
        auto it = m_Entities.find(id);
        if (it != m_Entities.end())
        {
            DestroyEntity(it->second);
        }
    }

    // ========================================================================
    // Поиск сущностей
    // ========================================================================

    Entity Scene::FindEntity(const std::string& name) const
    {
        for (const auto& [id, entity] : m_Entities)
        {
            auto tagIt = m_Tags.entities.find(id);
            if (tagIt != m_Tags.entities.end() && tagIt->second.Tag == name)
            {
                return entity;
            }
        }
        return Entity();
    }

    Entity Scene::FindEntityByTag(const std::string& tag) const
    {
        return FindEntity(tag);
    }

    std::vector<Entity> Scene::FindEntitiesByTag(const std::string& tag) const
    {
        std::vector<Entity> result;
        for (const auto& [id, entity] : m_Entities)
        {
            auto tagIt = m_Tags.entities.find(id);
            if (tagIt != m_Tags.entities.end() && tagIt->second.Tag == tag)
            {
                result.push_back(entity);
            }
        }
        return result;
    }

    std::vector<Entity> Scene::GetAllEntities() const
    {
        std::vector<Entity> result;
        for (const auto& [id, entity] : m_Entities)
        {
            result.push_back(entity);
        }
        return result;
    }

    // ========================================================================
    // Обновление
    // ========================================================================

    void Scene::Update(float deltaTime)
    {
        // Обновляем скрипты
        for (auto& [id, script] : m_Scripts.entities)
        {
            if (script.Enabled && script.Instance)
            {
                // TODO: вызов Lua-метода Update(dt)
            }
        }

        // Пользовательский callback
        if (m_UpdateCallback)
        {
            for (const auto& [id, entity] : m_Entities)
            {
                m_UpdateCallback(entity, deltaTime);
            }
        }
    }

    // ========================================================================
    // Рендеринг
    // ========================================================================

    void Scene::Render(Renderer& renderer)
    {
        // Сортировка по глубине (для 2D)
        m_SortedEntities.clear();
        for (const auto& [id, entity] : m_Entities)
        {
            m_SortedEntities.push_back(entity);
        }

        // TODO: сортировка по Z-глубине или layer

        // Отрисовка спрайтов
        for (const auto& entity : m_SortedEntities)
        {
            auto spriteIt = m_Sprites.entities.find(entity.GetID());
            auto transformIt = m_Transforms.entities.find(entity.GetID());

            if (spriteIt != m_Sprites.entities.end() &&
                transformIt != m_Transforms.entities.end())
            {
                const auto& sprite = spriteIt->second;
                const auto& transform = transformIt->second;

                Rectangle2D rect;
                rect.position = Vec2(transform.Position.x, transform.Position.y);
                rect.size = Vec2(1.0f, 1.0f); // TODO: из спрайта
                rect.color = sprite.Tint;

                if (sprite.TextureID != 0)
                {
                    renderer.DrawTexture(sprite.TextureID, rect, &sprite.Tint);
                }
                else
                {
                    renderer.DrawQuad(rect);
                }
            }
        }
    }

    // ========================================================================
    // Callback
    // ========================================================================

    void Scene::OnUpdateEntity(UpdateCallback callback)
    {
        m_UpdateCallback = callback;
    }

    // ========================================================================
    // Сериализация
    // ========================================================================

    std::string Scene::Serialize() const
    {
        json j;
        j["name"] = m_Name;
        j["entities"] = static_cast<int>(m_Entities.size());

        for (const auto& [id, entity] : m_Entities)
        {
            json entityJson;
            entityJson["id"] = id;

            auto tagIt = m_Tags.entities.find(id);
            if (tagIt != m_Tags.entities.end())
                entityJson["tag"] = tagIt->second.Tag;

            auto transformIt = m_Transforms.entities.find(id);
            if (transformIt != m_Transforms.entities.end())
            {
                auto& t = transformIt->second;
                entityJson["position"] = {t.Position.x, t.Position.y, t.Position.z};
                entityJson["scale"] = {t.Scale.x, t.Scale.y, t.Scale.z};
            }

            j["entities"].push_back(entityJson);
        }

        return j.dump(2);
    }

    bool Scene::Deserialize(const std::string& /*data*/)
    {
        // TODO: десериализация JSON в сущности
        return false;
    }

    // ========================================================================
    // Вспомогательные
    // ========================================================================

    EntityID Scene::GenerateID()
    {
        return m_NextID++;
    }

} // namespace Engine
