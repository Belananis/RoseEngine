// ============================================================================
// Main.cpp — Точка входа движка Rose
// ============================================================================
// Создаёт и запускает экземпляр Engine.
// ============================================================================

#include "engine/Application.h"
#include "engine/Engine.h"
#include "core/Log.h"

using namespace Engine;

// ============================================================================
// Пример пользовательского приложения
// ============================================================================

class RoseApp : public Application
{
public:
    RoseApp()
    {
        CORE_INFO("========================================");
        CORE_INFO("  Rose Engine Demo Application");
        CORE_INFO("========================================");
    }

    ~RoseApp() override
    {
        CORE_INFO("Завершение работы приложения");
    }

protected:
    bool OnInit() override
    {
        CORE_INFO("OnInit() — инициализация игры");

        // Создаём сущности
        Entity ground = CreateEntity("Ground");
        Entity player = CreateEntity("Player");

        CORE_INFO("Сцены и сущности созданы");
        return true;
    }

    void OnUpdate(float dt) override
    {
        // Обновление игровой логики
        // dt — время кадра в секундах

        // Проверка ввода
        InputManager& input = GetInput();

        if (input.IsKeyPressed(KeyCode::Escape))
        {
            Close();
        }

        if (input.IsKeyPressed(KeyCode::Space))
        {
            CORE_INFO("Space pressed! dt={0}", dt);
        }

        // Обновление FPS в заголовке окна
        Engine& engine = GetEngine();
        std::string title = "Rose Engine - " +
            std::to_string(static_cast<int>(engine.GetFPS())) + " FPS";
        GetWindow().SetTitle(title);
    }

    void OnRender() override
    {
        // Отрисовка игровых объектов
        // StaticRenderer::BeginScene(...);
        // StaticRenderer::DrawQuad(...);
        // StaticRenderer::EndScene();
    }

    void OnShutdown() override
    {
        CORE_INFO("OnShutdown() — очистка ресурсов");
    }
};

// ============================================================================
// Создание приложения (Entry Point)
// ============================================================================

Application* RoseApp_CreateApplication()
{
    return new RoseApp();
}

CREATE_APPLICATION(RoseApp)
