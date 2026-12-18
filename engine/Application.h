// ============================================================================
// Application.h — Интерфейс приложения (Entry Point)
// ============================================================================
// Определяет базовый класс Application, от которого наследуются все игры,
// построенные на движке Rose. Пользователь создаёт свой класс, наследуясь
// от Application, и переопределяет методы Init(), Update(), Render(),
// Shutdown() для реализации игровой логики.
// ============================================================================

#pragma once

#include "Engine.h"

namespace Engine {

    // --- Базовый класс приложения ---
    class ROSE_API Application
    {
    public:
        Application();
        virtual ~Application();

        // Запуск приложения (вызывает Engine::Run)
        void Run();

        // Запрос остановки
        void Close();

        // Геттер движка
        Engine& GetEngine() { return *m_Engine; }

    protected:
        // Переопределяются в наследуемых классах
        virtual bool OnInit() = 0;
        virtual void OnUpdate(float dt) = 0;
        virtual void OnRender() = 0;
        virtual void OnShutdown() {}

        // Доступ к подсистемам
        Window&        GetWindow()        { return m_Engine->GetWindow(); }
        Renderer&      GetRenderer()      { return m_Engine->GetRenderer(); }
        Scene&         GetScene()         { return m_Engine->GetScene(); }
        InputManager&  GetInput()         { return m_Engine->GetInputManager(); }
        AudioManager&  GetAudio()         { return m_Engine->GetAudioManager(); }
        AssetManager&  GetAssets()        { return m_Engine->GetAssetManager(); }
        ScriptManager& GetScripts()       { return m_Engine->GetScriptManager(); }

        // Создание сущности в сцене
        Entity CreateEntity(const std::string& name = "");

    private:
        std::unique_ptr<Engine> m_Engine;
    };

    // --- Макрос для создания точки входа ---
    // Используется в пользовательском коде:
    //   CREATE_APPLICATION(MyGame)
    // Генерирует int main() { return MyGame().Run(); }
    #define CREATE_APPLICATION(name) \
        Engine::Application* name##_CreateApplication(); \
        namespace Engine { \
            Application* CreateApplication() { return name##_CreateApplication(); } \
        } \
        int main(int argc, char** argv) { \
            auto app = CreateApplication(); \
            app->Run(); \
            delete app; \
            return 0; \
        } \
        Engine::Application* name##_CreateApplication()

} // namespace Engine
