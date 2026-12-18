// ============================================================================
// Editor.h — Главный класс редактора
// ============================================================================

#pragma once

#include "Core.h"
#include <GLFW/glfw3.h>

namespace Engine {

    class SceneHierarchy;
    class Inspector;
    class Toolbar;
    class AssetBrowser;
    class Console;

    class ROSE_API Editor
    {
    public:
        Editor();
        ~Editor();

        void Initialize(GLFWwindow* window);
        void Shutdown();
        void Render();

        // Панели
        SceneHierarchy* GetSceneHierarchy() const { return m_SceneHierarchy; }
        Inspector*      GetInspector()      const { return m_Inspector; }
        Toolbar*        GetToolbar()        const { return m_Toolbar; }
        AssetBrowser*   GetAssetBrowser()   const { return m_AssetBrowser; }
        Console*        GetConsole()        const { return m_Console; }

        // Состояние
        bool IsPlaying()  const { return m_Playing; }
        bool IsPaused()   const { return m_Paused; }

    private:
        void RenderToolbar();
        void RenderSceneHierarchy();
        void RenderInspector();
        void RenderAssetBrowser();
        void RenderConsole();
        void RenderViewport();

        GLFWwindow* m_Window = nullptr;

        // Панели редактора
        SceneHierarchy* m_SceneHierarchy = nullptr;
        Inspector*      m_Inspector = nullptr;
        Toolbar*        m_Toolbar = nullptr;
        AssetBrowser*   m_AssetBrowser = nullptr;
        Console*        m_Console = nullptr;

        // Состояние
        bool m_Playing = false;
        bool m_Paused = false;
        bool m_Initialized = false;
    };

} // namespace Engine
