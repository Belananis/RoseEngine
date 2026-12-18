// ============================================================================
// AssetManager.h — Менеджер загрузки ресурсов
// ============================================================================
// Кэширование и асинхронная загрузка ресурсов.
// ============================================================================

#pragma once

#include "Core.h"
#include "renderer/Texture.h"
#include <string>
#include <unordered_map>
#include <memory>
#include <functional>

namespace Engine {

    // --- Тип ресурса ---
    enum class AssetType
    {
        None,
        Texture,
        Model,
        Audio,
        Script,
        Font,
        Material,
        Scene
    };

    // --- Базовый ассет ---
    class ROSE_API Asset
    {
    public:
        Asset(AssetType type, const std::string& path);
        virtual ~Asset() = default;

        AssetType GetType() const { return m_Type; }
        const std::string& GetPath() const { return m_Path; }
        bool IsLoaded() const { return m_Loaded; }

        virtual bool Load() = 0;
        virtual void Unload() = 0;

    protected:
        AssetType m_Type;
        std::string m_Path;
        bool m_Loaded = false;
    };

    // --- Менеджер ассетов ---
    class ROSE_API AssetManager
    {
    public:
        AssetManager();
        ~AssetManager();

        // Загрузка ресурса
        template<typename T>
        std::shared_ptr<T> Load(const std::string& path);

        // Получение из кэша
        template<typename T>
        std::shared_ptr<T> Get(const std::string& path);

        // Проверка наличия
        bool HasAsset(const std::string& path) const;

        // Удаление из кэша
        void Unload(const std::string& path);
        void UnloadAll();

        // Загрузка с прогрессом
        using ProgressCallback = std::function<void(float)>;
        void LoadAsync(const std::string& path, ProgressCallback callback);

        // Статистика
        size_t GetCacheSize() const { return m_Cache.size(); }

    private:
        std::unordered_map<std::string, std::shared_ptr<Asset>> m_Cache;
    };

    // ========================================================================
    // Шаблоны (реализация в .cpp)
    // ========================================================================

    template<typename T>
    std::shared_ptr<T> AssetManager::Load(const std::string& path)
    {
        auto it = m_Cache.find(path);
        if (it != m_Cache.end())
        {
            return std::dynamic_pointer_cast<T>(it->second);
        }

        // Создаём новый ассет
        std::shared_ptr<T> asset = std::make_shared<T>(path);
        if (asset->Load())
        {
            m_Cache[path] = asset;
            CORE_INFO("Ассет загружен: {0}", path);
        }
        else
        {
            CORE_ERROR("Не удалось загрузить ассет: {0}", path);
        }

        return asset;
    }

    template<typename T>
    std::shared_ptr<T> AssetManager::Get(const std::string& path)
    {
        auto it = m_Cache.find(path);
        if (it != m_Cache.end())
        {
            return std::dynamic_pointer_cast<T>(it->second);
        }
        return nullptr;
    }

} // namespace Engine
