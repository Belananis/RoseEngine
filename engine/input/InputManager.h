// ============================================================================
// InputManager.h — Менеджер ввода (глобальный доступ)
// ============================================================================
// Отслеживает состояние всех клавиш и кнопок мыши.
// Предоставляет API для проверки нажатий и удержаний.
// ============================================================================

#pragma once

#include "Core.h"
#include "KeyCodes.h"
#include "MouseCodes.h"
#include "window/Window.h"
#include <vector>
#include <bitset>

namespace Engine {

    class ROSE_API InputManager
    {
    public:
        InputManager();
        ~InputManager();

        // Инициализация
        void Initialize(Window& window);

        // Обновление состояния ввода (вызывается каждый кадр)
        void Update();

        // --- Клавиатура ---
        bool IsKeyPressed(KeyCode key) const;
        bool IsKeyReleased(KeyCode key) const;
        bool IsKeyDown(KeyCode key) const;

        // --- Мышь ---
        bool IsMouseButtonDown(MouseCode button) const;
        bool IsMouseButtonUp(MouseCode button) const;
        Vec2 GetMousePosition() const;
        Vec2 GetMouseDelta() const;
        Vec2 GetScrollOffset() const;

        // Блокировка курсора
        void LockCursor(bool locked);

        // Регистрация callback-ов
        using KeyCallback = std::function<void(KeyCode, int)>;
        using MouseCallback = std::function<void(MouseCode, int)>;
        using MoveCallback = std::function<Vec2(float, float)>;

        void OnKeyPress(KeyCallback cb)   { m_KeyPressCallbacks.push_back(cb); }
        void OnMouseButton(MouseCallback cb) { m_MouseCallbacks.push_back(cb); }
        void OnMouseMove(MoveCallback cb) { m_MoveCallback = cb; }

        // Получение окна
        Window& GetWindow() const { return *m_Window; }

        // Singleton access
        static InputManager& Get();

    private:
        // Обработчики событий GLFW
        void OnKeyEvent(int key, int action, int mods);
        void OnMouseButtonEvent(int button, int action);
        void OnMouseMoveEvent(float x, float y);
        void OnScrollEvent(float xoffset, float yoffset);

        // Данные
        Window* m_Window = nullptr;

        // Состояние клавиш
        std::vector<bool> m_KeyStates;
        std::vector<bool> m_KeyPressedThisFrame;
        std::vector<bool> m_KeyReleasedThisFrame;

        // Состояние мыши
        std::vector<bool> m_MouseButtons;
        Vec2 m_MousePosition;
        Vec2 m_MouseDelta;
        Vec2 m_ScrollOffset;

        // Callback-и
        std::vector<KeyCallback>    m_KeyPressCallbacks;
        std::vector<MouseCallback>  m_MouseCallbacks;
        MoveCallback                m_MoveCallback;

        // Singleton instance
        static InputManager* s_Instance;
    };

} // namespace Engine
