// ============================================================================
// Engine.h — Главный заголовочный файл движка Rose
// ============================================================================
// Определяет класс Engine — точку входа и управления жизненным циклом движка.
// Инкапсулирует инициализацию, основной цикл и завершение всех подсистем.
// ============================================================================

#pragma once

#include <memory>
#include <string>
#include <functional>
#include <chrono>

#include "core/Core.h"
#include "window/Window.h"
#include "renderer/Renderer.h"
#include "scene/Scene.h"
#include "event/EventLoop.h"
#include "input/InputManager.h"
#include "audio/AudioManager.h"
#include "asset/AssetManager.h"
#include "networking/NetworkManager.h"
#include "scripting/ScriptManager.h"
#include "debug/Profiler.h"
#include "serialization/SaveSystem.h"

namespace Engine {

    // --- Структура конфигурации движка ---
    struct EngineConfig
    {
        std::string engineName    = "Rose Engine";
        std::string engineVersion = "1.0.0";

        // Настройки окна
        struct WindowConfig
        {
            uint32_t width  = 1280;
            uint32_t height = 720;
            std::string title = "Rose Engine Window";
            bool resizable = true;
            bool fullscreen = false;
        } window;

        // Настройки рендерера
        struct RendererConfig
        {
            int majorVersion = 3;
            int minorVersion = 3;
            bool vsync = true;
            float clearColorR = 0.1f;
            float clearColorG = 0.1f;
            float clearColorB = 0.1f;
            float clearColorA = 1.0f;
        } renderer;

        // Настройки физики
        struct PhysicsConfig
        {
            bool enabled = true;
            float gravityY = -9.81f;
            int maxSubSteps = 8;
            float fixedTimeStep = 1.0f / 60.0f;
        } physics;

        // Настройки аудио
        struct AudioConfig
        {
            bool enabled = true;
            float masterVolume = 1.0f;
            int outputDeviceIndex = -1; // -1 = дефолтное устройство
        } audio;

        // Настройки скриптов
        struct ScriptingConfig
        {
            bool enabled = true;
            std::string defaultScript = "";
        } scripting;

        // Настройки сети
        struct NetworkConfig
        {
            bool enabled = false;
            uint16_t listenPort = 8080;
            uint32_t maxClients = 32;
        } network;
    };

    // --- Перечисление состояний движка ---
    enum class EngineState
    {
        Initializing,
        Running,
        Paused,
        Stopping,
        Stopped
    };

    // --- Класс Engine ---
    class ROSE_API Engine
    {
    public:
        Engine();
        ~Engine();

        // Инициализация движка с конфигурацией
        bool Initialize(const EngineConfig& config);

        // Запуск основного цикла
        void Run();

        // Запрос остановки движка
        void Shutdown();

        // Пауза/возобновление
        void Pause();
        void Resume();

        // --- Геттеры подсистем (синглтон-стиль) ---
        Window&        GetWindow()        const { return *m_Window; }
        Renderer&      GetRenderer()      const { return *m_Renderer; }
        Scene&         GetScene()         const { return *m_CurrentScene; }
        EventLoop&     GetEventLoop()     const { return *m_EventLoop; }
        InputManager&  GetInputManager()  const { return *m_InputManager; }
        AudioManager&  GetAudioManager()  const { return *m_AudioManager; }
        AssetManager&  GetAssetManager()  const { return *m_AssetManager; }
        ScriptManager& GetScriptManager() const { return *m_ScriptManager; }
        Profiler&      GetProfiler()      const { return *m_Profiler; }
        SaveSystem&    GetSaveSystem()    const { return *m_SaveSystem; }

        // Получение текущей конфигурации
        const EngineConfig& GetConfig() const { return m_Config; }

        // Получение состояния движка
        EngineState GetState() const { return m_State; }

        // Получение FPS
        float GetFPS() const { return m_CurrentFPS; }

        // Получение среднего времени кадра (мс)
        float GetFrameTime() const { return m_FrameTimeMs; }

        // --- Callback-и жизненного цикла ---
        using InitCallback     = std::function<void()>;
        using ShutdownCallback = std::function<void()>;
        using UpdateCallback   = std::function<void(float dt)>;
        using RenderCallback   = std::function<void()>;
        using FixedUpdateCallback = std::function<void(float dt)>;

        void OnEngineInit(InitCallback cb)       { m_InitCallback = cb; }
        void OnEngineShutdown(ShutdownCallback cb) { m_ShutdownCallback = cb; }
        void OnUpdate(UpdateCallback cb)          { m_UpdateCallback = cb; }
        void OnRender(RenderCallback cb)          { m_RenderCallback = cb; }
        void OnFixedUpdate(FixedUpdateCallback cb) { m_FixedUpdateCallback = cb; }

    private:
        // Основной игровой цикл
        void GameLoop();

        // Обработка событий
        void ProcessEvents();

        // Фиксированный шаг физики
        void FixedUpdate(float dt);

        // Обновление FPS
        void UpdateFPS();

        // --- Подсистемы ---
        std::unique_ptr<Window>        m_Window;
        std::unique_ptr<Renderer>      m_Renderer;
        std::unique_ptr<EventLoop>     m_EventLoop;
        std::unique_ptr<InputManager>  m_InputManager;
        std::unique_ptr<AudioManager>  m_AudioManager;
        std::unique_ptr<AssetManager>  m_AssetManager;
        std::unique_ptr<ScriptManager> m_ScriptManager;
        std::unique_ptr<SaveSystem>    m_SaveSystem;

        // Сцена (пока одна, в будущем — менеджер сцен)
        std::shared_ptr<Scene> m_CurrentScene;

        // Конфигурация
        EngineConfig m_Config;

        // Состояние
        EngineState m_State = EngineState::Initializing;
        bool m_Running = false;
        bool m_Paused = false;

        // Цикл
        std::chrono::high_resolution_clock::time_point m_LastFrameTime;
        float m_FrameTimeMs = 0.0f;
        float m_Accumulator = 0.0f;
        float m_CurrentFPS = 0.0f;
        int   m_FrameCount = 0;
        float m_FPSTimer = 0.0f;

        // Callback-и жизненного цикла
        InitCallback     m_InitCallback;
        ShutdownCallback m_ShutdownCallback;
        UpdateCallback   m_UpdateCallback;
        RenderCallback   m_RenderCallback;
        FixedUpdateCallback m_FixedUpdateCallback;

        // Профайлер
        std::unique_ptr<Profiler> m_Profiler;
    };

    // --- Фабричная функция для создания Engine ---
    ROSE_API std::unique_ptr<Engine> CreateEngine();

} // namespace Engine
