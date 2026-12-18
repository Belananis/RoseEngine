// ============================================================================
// GLFWWindow.h — Реализация окна на GLFW
// ============================================================================
// Конкретная реализация Window с использованием библиотеки GLFW.
// Управляет созданием окна, обработкой событий GLFW и OpenGL контекстом.
// ============================================================================

#pragma once

#include "Window.h"
#include <GLFW/glfw3.h>

namespace Engine {

    class ROSE_API GLFWWindow : public Window
    {
    public:
        GLFWWindow(const WindowProps& props);
        ~GLFWWindow() override;

        // Переопределения
        void Update() override;
        void SwapBuffers() override;
        uint32_t GetWidth()  const override { return m_Data.width; }
        uint32_t GetHeight() const override { return m_Data.height; }
        void SetWidth(uint32_t width) override;
        void SetHeight(uint32_t height) override;
        void SetTitle(const std::string& title) override;
        void SetCursorLock(bool locked) override;
        Vec2 GetMousePosition() override;
        void SetEventCallback(const EventCallback& callback) override;
        void SetRenderCallback(const RenderCallback& callback) override;
        bool IsInitialized() const override { return m_Initialized; }
        bool IsClosed()  const override { return m_Closed; }

        // Получение нативного окна (для интеграции)
        GLFWwindow* GetNativeWindow() const { return m_Window; }

    private:
        struct WindowData
        {
            std::string title;
            uint32_t width;
            uint32_t height;
            bool resizable;
            EventCallback eventCallback;
            RenderCallback renderCallback;
        };

        void Initialize(const WindowProps& props);
        void Shutdown();

        // Статические callback-и GLFW
        static void GLFWDisplayCallback(GLFWwindow* window);
        static void GLFWKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void GLFWMouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
        static void GLFWMouseMoveCallback(GLFWwindow* window, double xpos, double ypos);
        static void GLFWMouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
        static void GLFWWindowSizeCallback(GLFWwindow* window, int width, int height);
        static void GLFWWindowCloseCallback(GLFWwindow* window);

        // Данные
        GLFWwindow* m_Window;
        WindowData  m_Data;
        bool        m_Initialized = false;
        bool        m_Closed = false;
    };

} // namespace Engine
