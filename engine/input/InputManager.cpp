// ============================================================================
// InputManager.cpp — Реализация менеджера ввода
// ============================================================================
// Отслеживание состояния клавиатуры и мыши.
// Привязка callback-ов к событиям GLFW.
// ============================================================================

#include "InputManager.h"
#include "core/Log.h"
#include "window/GLFWWindow.h"
#include <GLFW/glfw3.h>

namespace Engine {

    // Singleton
    InputManager* InputManager::s_Instance = nullptr;

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    InputManager::InputManager()
    {
        m_KeyStates.resize(512, false);
        m_KeyPressedThisFrame.resize(512, false);
        m_KeyReleasedThisFrame.resize(512, false);
        m_MouseButtons.resize(8, false);

        if (!s_Instance)
            s_Instance = this;

        CORE_INFO("InputManager инициализирован");
    }

    InputManager::~InputManager()
    {
        if (s_Instance == this)
            s_Instance = nullptr;
    }

    InputManager& InputManager::Get()
    {
        ROSE_CORE_ASSERT(s_Instance, "InputManager не инициализирован!");
        return *s_Instance;
    }

    // ========================================================================
    // Инициализация
    // ========================================================================

    void InputManager::Initialize(Window& window)
    {
        m_Window = &window;

        GLFWwindow* glfwWindow = static_cast<GLFWWindow*>(&window)->GetNativeWindow();

        // Привязка callback-ов GLFW
        glfwSetKeyCallback(glfwWindow, [](GLFWwindow* w, int key, int scancode, int action, int mods) {
            InputManager* im = InputManager::Get();
            if (im)
                im->OnKeyEvent(key, action, mods);
        });

        glfwSetMouseButtonCallback(glfwWindow, [](GLFWwindow* w, int button, int action, int mods) {
            InputManager* im = InputManager::Get();
            if (im)
                im->OnMouseButtonEvent(button, action);
        });

        glfwSetCursorPosCallback(glfwWindow, [](GLFWwindow* w, double xpos, double ypos) {
            InputManager* im = InputManager::Get();
            if (im)
                im->OnMouseMoveEvent(static_cast<float>(xpos), static_cast<float>(ypos));
        });

        glfwSetScrollCallback(glfwWindow, [](GLFWwindow* w, double xoffset, double yoffset) {
            InputManager* im = InputManager::Get();
            if (im)
                im->OnScrollEvent(static_cast<float>(xoffset), static_cast<float>(yoffset));
        });
    }

    // ========================================================================
    // Обновление
    // ========================================================================

    void InputManager::Update()
    {
        // Сброс флагов "нажато в этом кадре"
        for (size_t i = 0; i < m_KeyPressedThisFrame.size(); i++)
            m_KeyPressedThisFrame[i] = false;

        for (size_t i = 0; i < m_KeyReleasedThisFrame.size(); i++)
            m_KeyReleasedThisFrame[i] = false;

        m_MouseDelta = Vec2(0.0f, 0.0f);
        m_ScrollOffset = Vec2(0.0f, 0.0f);
    }

    // ========================================================================
    // Клавиатура
    // ========================================================================

    bool InputManager::IsKeyPressed(KeyCode key) const
    {
        int keyCode = static_cast<int>(key);
        if (keyCode < 0 || keyCode >= static_cast<int>(m_KeyStates.size()))
            return false;

        // Нажата и не была нажата в прошлом кадре
        return m_KeyStates[keyCode] && !m_KeyPressedThisFrame[keyCode];
    }

    bool InputManager::IsKeyReleased(KeyCode key) const
    {
        int keyCode = static_cast<int>(key);
        if (keyCode < 0 || keyCode >= static_cast<int>(m_KeyStates.size()))
            return false;

        return !m_KeyStates[keyCode] && m_KeyReleasedThisFrame[keyCode];
    }

    bool InputManager::IsKeyDown(KeyCode key) const
    {
        int keyCode = static_cast<int>(key);
        if (keyCode < 0 || keyCode >= static_cast<int>(m_KeyStates.size()))
            return false;

        return m_KeyStates[keyCode];
    }

    // ========================================================================
    // Мышь
    // ========================================================================

    bool InputManager::IsMouseButtonDown(MouseCode button) const
    {
        int btn = static_cast<int>(button);
        if (btn < 0 || btn >= static_cast<int>(m_MouseButtons.size()))
            return false;

        return m_MouseButtons[btn];
    }

    bool InputManager::IsMouseButtonUp(MouseCode button) const
    {
        return !IsMouseButtonDown(button);
    }

    Vec2 InputManager::GetMousePosition() const
    {
        return m_MousePosition;
    }

    Vec2 InputManager::GetMouseDelta() const
    {
        return m_MouseDelta;
    }

    Vec2 InputManager::GetScrollOffset() const
    {
        return m_ScrollOffset;
    }

    void InputManager::LockCursor(bool locked)
    {
        if (m_Window)
            m_Window->SetCursorLock(locked);
    }

    // ========================================================================
    // Обработчики событий
    // ========================================================================

    void InputManager::OnKeyEvent(int key, int action, int /*mods*/)
    {
        bool isPressed = (action == GLFW_PRESS);
        bool isReleased = (action == GLFW_RELEASE);

        if (key >= 0 && key < static_cast<int>(m_KeyStates.size()))
        {
            bool wasPressed = m_KeyStates[key];
            m_KeyStates[key] = isPressed;

            if (isPressed && !wasPressed)
            {
                m_KeyPressedThisFrame[key] = true;
                // Вызываем callback-и
                for (auto& cb : m_KeyPressCallbacks)
                    cb(static_cast<KeyCode>(key), 0);
            }

            if (isReleased && wasPressed)
            {
                m_KeyReleasedThisFrame[key] = true;
            }
        }
    }

    void InputManager::OnMouseButtonEvent(int button, int action)
    {
        bool isPressed = (action == GLFW_PRESS);

        if (button >= 0 && button < static_cast<int>(m_MouseButtons.size()))
        {
            m_MouseButtons[button] = isPressed;

            for (auto& cb : m_MouseCallbacks)
                cb(static_cast<MouseCode>(button), action);
        }
    }

    void InputManager::OnMouseMoveEvent(float x, float y)
    {
        m_MouseDelta.x = x - m_MousePosition.x;
        m_MouseDelta.y = y - m_MousePosition.y;
        m_MousePosition.x = x;
        m_MousePosition.y = y;

        if (m_MoveCallback)
            m_MoveCallback(x, y);
    }

    void InputManager::OnScrollEvent(float xoffset, float yoffset)
    {
        m_ScrollOffset.x = xoffset;
        m_ScrollOffset.y = yoffset;
    }

} // namespace Engine
