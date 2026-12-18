// ============================================================================
// Application.cpp — Реализация Application
// ============================================================================
// Реализует точку входа и связывание Engine с пользовательским приложением.
// Создаёт экземпляр Engine, передаёт ему конфигурацию и делегирует вызовы
// методов жизненного цикла пользовательскому классу-наследнику.
// ============================================================================

#include "Application.h"
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace Engine {

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    Application::Application()
    {
        CORE_INFO("Создание приложения...");

        // Загрузка конфигурации из файла
        EngineConfig config;
        LoadConfig("config.json", config);

        // Создание и инициализация движка
        m_Engine = CreateEngine();
        if (!m_Engine->Initialize(config))
        {
            CORE_ERROR("Не удалось инициализировать движок!");
            return;
        }

        // Подключение callback-ов к движку
        m_Engine->OnUpdate([this](float dt) { OnUpdate(dt); });
        m_Engine->OnRender([this]() { OnRender(); });
        m_Engine->OnEngineShutdown([this]() { OnShutdown(); });

        // Вызов пользовательской инициализации
        if (!OnInit())
        {
            CORE_ERROR("OnInit() вернул false!");
        }
    }

    Application::~Application()
    {
        CORE_INFO("Уничтожение приложения...");
        if (m_Engine)
            m_Engine->Shutdown();
    }

    // ========================================================================
    // Запуск
    // ========================================================================

    void Application::Run()
    {
        if (m_Engine && m_Engine->GetState() == EngineState::Running)
        {
            m_Engine->Run();
        }
    }

    void Application::Close()
    {
        if (m_Engine)
            m_Engine->Shutdown();
    }

    // ========================================================================
    // Создание сущности
    // ========================================================================

    Entity Application::CreateEntity(const std::string& name)
    {
        return m_Engine->GetScene().CreateEntity(name);
    }

    // ========================================================================
    // Загрузка конфигурации
    // ========================================================================

    void Application::LoadConfig(const std::string& path, EngineConfig& config)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            CORE_WARN("Файл конфигурации '{0}' не найден, используются значения по умолчанию", path);
            return;
        }

        try
        {
            json j;
            file >> j;

            // Окно
            if (j.contains("window"))
            {
                auto& w = j["window"];
                if (w.contains("width"))    config.window.width = w["width"];
                if (w.contains("height"))   config.window.height = w["height"];
                if (w.contains("title"))    config.window.title = w["title"];
                if (w.contains("resizable")) config.window.resizable = w["resizable"];
            }

            // Рендерер
            if (j.contains("renderer"))
            {
                auto& r = j["renderer"];
                if (r.contains("vsync"))    config.renderer.vsync = r["vsync"];
                if (r.contains("clearR"))   config.renderer.clearColorR = r["clearR"];
                if (r.contains("clearG"))   config.renderer.clearColorG = r["clearG"];
                if (r.contains("clearB"))   config.renderer.clearColorB = r["clearB"];
            }

            // Аудио
            if (j.contains("audio"))
            {
                auto& a = j["audio"];
                if (a.contains("masterVolume"))
                    config.audio.masterVolume = a["masterVolume"];
            }

            CORE_INFO("Конфигурация загружена из '{0}'", path);
        }
        catch (const std::exception& e)
        {
            CORE_ERROR("Ошибка парсинга конфигурации: {0}", e.what());
        }
    }

} // namespace Engine
