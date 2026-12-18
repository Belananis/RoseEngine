// ============================================================================
// GLFWWindow.cpp — Реализация окна на GLFW
// ============================================================================
// Создание окна, настройка OpenGL контекста, обработка событий GLFW.
// ============================================================================

#include "GLFWWindow.h"
#include "core/Log.h"
#include "event/Event.h"

namespace Engine {

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    GLFWWindow::GLFWWindow(const WindowProps& props)
        : m_Data(props.title, props.width, props.height, props.resizable)
    {
        Initialize(props);
    }

    GLFWWindow::~GLFWWindow()
    {
        Shutdown();
    }

    // ========================================================================
    // Инициализация
    // ========================================================================

    void GLFWWindow::Initialize(const WindowProps& props)
    {
        m_Data.title = props.title;
        m_Data.width = props.width;
        m_Data.height = props.height;

        CORE_INFO("Создание окна '{0}' ({1}x{2})", props.title, props.width, props.height);

        // Инициализация GLFW
        if (!m_Initialized)
        {
            int result = glfwInit();
            if (result != GLFW_TRUE)
            {
                CORE_ERROR("glfwInit() не удался!");
                return;
            }
        }

        // Настройка OpenGL версии
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

        // Создание окна
        m_Window = glfwCreateWindow(
            static_cast<int>(props.width),
            static_cast<int>(props.height),
            props.title.c_str(),
            nullptr,
            nullptr
        );

        if (!m_Window)
        {
            CORE_ERROR("Не удалось создать окно GLFW!");
            glfwTerminate();
            return;
        }

        // Создание контекста
        glfwMakeContextCurrent(m_Window);
        glfwSwapInterval(1); // VSync

        // Привязка данных к окну
        glfwSetWindowUserPointer(m_Window, &m_Data);

        // Callback-и
        SetVSync(true);
        m_Initialized = true;
        m_Closed = false;
    }

    // ========================================================================
    // Завершение
    // ========================================================================

    void GLFWWindow::Shutdown()
    {
        if (m_Window)
        {
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;
        }
        m_Closed = true;
        CORE_INFO("Окно закрыто");
    }

    // ========================================================================
    // Обновление / Swap
    // ========================================================================

    void GLFWWindow::Update()
    {
        glfwPollEvents();

        if (m_Data.renderCallback)
            m_Data.renderCallback();

        if (m_Closed)
            return;

        SwapBuffers();
    }

    void GLFWWindow::SwapBuffers()
    {
        glfwSwapBuffers(m_Window);
    }

    // ========================================================================
    // Свойства окна
    // ========================================================================

    void GLFWWindow::SetWidth(uint32_t width)
    {
        m_Data.width = width;
        glfwSetWindowSize(m_Window, static_cast<int>(width), static_cast<int>(m_Data.height));
    }

    void GLFWWindow::SetHeight(uint32_t height)
    {
        m_Data.height = height;
        glfwSetWindowSize(m_Window, static_cast<int>(m_Data.width), static_cast<int>(height));
    }

    void GLFWWindow::SetTitle(const std::string& title)
    {
        m_Data.title = title;
        glfwSetWindowTitle(m_Window, title.c_str());
    }

    void GLFWWindow::SetCursorLock(bool locked)
    {
        glfwSetInputMode(m_Window, GLFW_CURSOR,
            locked ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }

    Vec2 GLFWWindow::GetMousePosition()
    {
        double x, y;
        glfwGetCursorPos(m_Window, &x, &y);
        return Vec2(static_cast<float>(x), static_cast<float>(y));
    }

    void GLFWWindow::SetEventCallback(const EventCallback& callback)
    {
        m_Data.eventCallback = callback;

        glfwSetKeyCallback(m_Window, GLFWWindow::GLFWKeyCallback);
        glfwSetMouseButtonCallback(m_Window, GLFWWindow::GLFWMouseButtonCallback);
        glfwSetCursorPosCallback(m_Window, GLFWWindow::GLFWMouseMoveCallback);
        glfwSetScrollCallback(m_Window, GLFWWindow::GLFWMouseScrollCallback);
        glfwSetWindowSizeCallback(m_Window, GLFWWindow::GLFWWindowSizeCallback);
        glfwSetWindowCloseCallback(m_Window, GLFWWindow::GLFWWindowCloseCallback);
    }

    void GLFWWindow::SetRenderCallback(const RenderCallback& callback)
    {
        m_Data.renderCallback = callback;
    }

    void GLFWWindow::SetVSync(bool enabled)
    {
        glfwSwapInterval(enabled ? 1 : 0);
    }

    // ========================================================================
    // Статические callback-и
    // ========================================================================

    void GLFWWindow::GLFWDisplayCallback(GLFWwindow* window)
    {
        WindowData* data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        if (data->renderCallback)
            data->renderCallback();
    }

    void GLFWWindow::GLFWKeyCallback(GLFWwindow* window, int key, int, int action, int)
    {
        WindowData* data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        if (data->eventCallback)
        {
            // Создаём событие клавиши
            // (реализация зависит от системы событий)
        }
    }

    void GLFWWindow::GLFWMouseButtonCallback(GLFWwindow* window, int button, int action, int)
    {
        WindowData* data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        if (data->eventCallback)
        {
            // Создаём событие мыши
        }
    }

    void GLFWWindow::GLFWMouseMoveCallback(GLFWwindow* window, double xpos, double ypos)
    {
        WindowData* data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        if (data->eventCallback)
        {
            // Создаём событие движения мыши
        }
    }

    void GLFWWindow::GLFWMouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
    {
        WindowData* data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        if (data->eventCallback)
        {
            // Создаём событие скролла
        }
    }

    void GLFWWindow::GLFWWindowSizeCallback(GLFWwindow* window, int width, int height)
    {
        WindowData* data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        data->width = static_cast<uint32_t>(width);
        data->height = static_cast<uint32_t>(height);

        // Уведомляем рендерер об изменении размера
        CORE_INFO("Размер окна изменён: {0}x{1}", width, height);
    }

    void GLFWWindow::GLFWWindowCloseCallback(GLFWwindow* window)
    {
        WindowData* data = static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        data->eventCallback(EventClose());
        static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window))->m_Closed = true;
    }

    // ========================================================================
    // Фабрика
    // ========================================================================

    Window* Window::Create(const WindowProps& props)
    {
        return new GLFWWindow(props);
    }

} // namespace Engine
