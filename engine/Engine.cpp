// ============================================================================
// Engine.cpp — Реализация класса Engine
// ============================================================================
// Основной класс управления жизненным циклом движка.
// Инициализирует все подсистемы, запускает игровой цикл, обрабатывает
// события и координирует работу всех модулей.
// ============================================================================

#include "Engine.h"
#include "renderer/OpenGLRenderer.h"
#include "window/GLFWWindow.h"
#include "physics/PhysicsWorld.h"
#include "debug/DebugDraw.h"
#include <iostream>

namespace Engine {

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    Engine::Engine()
    {
        CORE_INFO("Инициализация Rose Engine...");
    }

    Engine::~Engine()
    {
        CORE_INFO("Завершение работы Rose Engine...");
        Shutdown();
    }

    // ========================================================================
    // Инициализация
    // ========================================================================

    bool Engine::Initialize(const EngineConfig& config)
    {
        m_Config = config;
        m_State = EngineState::Initializing;

        // 1. Инициализация окна
        CORE_INFO("Создание окна...");
        m_Window = std::make_unique<GLFWWindow>(
            config.window.width,
            config.window.height,
            config.window.title
        );
        if (!m_Window->IsInitialized())
        {
            CORE_ERROR("Не удалось создать окно!");
            return false;
        }

        // 2. Инициализация OpenGL
        CORE_INFO("Инициализация OpenGL...");
        if (!Platform::OpenGL::Init())
        {
            CORE_ERROR("Не удалось инициализировать OpenGL!");
            return false;
        }

        // 3. Инициализация рендерера
        CORE_INFO("Создание рендерера...");
        m_Renderer = std::make_unique<OpenGLRenderer>(config.renderer);
        m_Renderer->Initialize();

        // 4. Инициализация системы событий
        CORE_INFO("Создание системы событий...");
        m_EventLoop = std::make_unique<EventLoop>();

        // 5. Инициализация ввода
        CORE_INFO("Инициализация ввода...");
        m_InputManager = std::make_unique<InputManager>();
        m_InputManager->Initialize(*m_Window);

        // 6. Инициализация аудио
        if (config.audio.enabled)
        {
            CORE_INFO("Инициализация аудио...");
            m_AudioManager = std::make_unique<AudioManager>(config.audio);
            m_AudioManager->Initialize();
        }

        // 7. Инициализация менеджера ассетов
        CORE_INFO("Создание менеджера ассетов...");
        m_AssetManager = std::make_unique<AssetManager>();

        // 8. Инициализация скриптов
        if (config.scripting.enabled)
        {
            CORE_INFO("Инициализация скриптов...");
            m_ScriptManager = std::make_unique<ScriptManager>();
            m_ScriptManager->Initialize();
        }

        // 9. Инициализация системы сохранений
        CORE_INFO("Создание системы сохранений...");
        m_SaveSystem = std::make_unique<SaveSystem>();

        // 10. Инициализация профайлера
        m_Profiler = std::make_unique<Profiler>();

        // 11. Создание начальной сцены
        CORE_INFO("Создание начальной сцены...");
        m_CurrentScene = std::make_shared<Scene>();

        // 12. Инициализация физического мира
        if (config.physics.enabled)
        {
            PhysicsWorld::Initialize(config.physics.gravityY);
        }

        // Вызываем пользовательский callback инициализации
        if (m_InitCallback)
            m_InitCallback();

        m_State = EngineState::Running;
        m_Running = true;

        CORE_INFO("Rose Engine успешно инициализирован!");
        return true;
    }

    // ========================================================================
    // Основной цикл
    // ========================================================================

    void Engine::Run()
    {
        CORE_INFO("Запуск основного цикла...");
        m_LastFrameTime = std::chrono::high_resolution_clock::now();

        while (m_Running && m_State != EngineState::Stopping)
        {
            // Измеряем время кадра
            auto now = std::chrono::high_resolution_clock::now();
            float frameTime = std::chrono::duration<float, std::milli>(
                now - m_LastFrameTime
            ).count() / 1000.0f;
            m_LastFrameTime = now;

            // Ограничение по времени кадра
            if (frameTime > 0.25f)
                frameTime = 0.25f;

            m_FrameTimeMs = frameTime * 1000.0f;

            if (!m_Paused)
            {
                // Обновляем FPS
                UpdateFPS();

                // Обрабатываем события
                ProcessEvents();

                // Фиксированный шаг физики
                m_Accumulator += frameTime;
                while (m_Accumulator >= m_Config.physics.fixedTimeStep)
                {
                    FixedUpdate(m_Config.physics.fixedTimeStep);
                    m_Accumulator -= m_Config.physics.fixedTimeStep;
                }

                // Обновление сцены
                m_CurrentScene->Update(frameTime);

                // Пользовательский update callback
                if (m_UpdateCallback)
                    m_UpdateCallback(frameTime);

                // Рендеринг
                Render();

                // Пользовательский render callback
                if (m_RenderCallback)
                    m_RenderCallback();

                // Обновление аудио
                if (m_AudioManager)
                    m_AudioManager->Update();
            }
        }

        Shutdown();
    }

    // ========================================================================
    // Обработка событий
    // ========================================================================

    void Engine::ProcessEvents()
    {
        m_EventLoop->Poll();
        m_InputManager->Update();
    }

    // ========================================================================
    // Фиксированный шаг физики
    // ========================================================================

    void Engine::FixedUpdate(float dt)
    {
        if (m_Config.physics.enabled)
        {
            PhysicsWorld::Step(dt);
        }

        if (m_FixedUpdateCallback)
            m_FixedUpdateCallback(dt);
    }

    // ========================================================================
    // Рендеринг
    // ========================================================================

    void Engine::Render()
    {
        // Очистка экрана
        m_Renderer->Clear(
            m_Config.renderer.clearColorR,
            m_Config.renderer.clearColorG,
            m_Config.renderer.clearColorB,
            m_Config.renderer.clearColorA
        );

        // Отрисовка сцены
        m_CurrentScene->Render(*m_Renderer);

        // Отрисовка отладочных примитивов
        DebugDraw::Render(*m_Renderer);

        // Swap buffers
        m_Window->SwapBuffers();
    }

    // ========================================================================
    // Обновление FPS
    // ========================================================================

    void Engine::UpdateFPS()
    {
        m_FrameCount++;
        m_FPSTimer += m_FrameTimeMs / 1000.0f;

        if (m_FPSTimer >= 1.0f)
        {
            m_CurrentFPS = static_cast<float>(m_FrameCount) / m_FPSTimer;
            m_FrameCount = 0;
            m_FPSTimer = 0.0f;
        }
    }

    // ========================================================================
    // Управление состоянием
    // ========================================================================

    void Engine::Shutdown()
    {
        if (m_State == EngineState::Stopped)
            return;

        CORE_INFO("Остановка движка...");
        m_State = EngineState::Stopping;
        m_Running = false;
        m_Paused = false;

        // Вызываем пользовательский callback завершения
        if (m_ShutdownCallback)
            m_ShutdownCallback();

        // Останавливаем подсистемы в обратном порядке
        m_Profiler.reset();
        m_SaveSystem.reset();
        m_ScriptManager.reset();
        m_AssetManager.reset();
        m_AudioManager.reset();
        m_InputManager.reset();
        m_EventLoop.reset();
        m_CurrentScene.reset();
        m_Renderer.reset();
        m_Window.reset();

        m_State = EngineState::Stopped;
        CORE_INFO("Движок остановлен.");
    }

    void Engine::Pause()
    {
        m_Paused = true;
        CORE_INFO("Движок приостановлен.");
    }

    void Engine::Resume()
    {
        m_Paused = false;
        CORE_INFO("Движок возобновлён.");
    }

    // ========================================================================
    // Фабричная функция
    // ========================================================================

    std::unique_ptr<Engine> CreateEngine()
    {
        return std::make_unique<Engine>();
    }

} // namespace Engine
