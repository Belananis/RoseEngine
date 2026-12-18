// ============================================================================
// MouseCodes.h — Маппинг кнопок мыши
// ============================================================================
// Определяет кнопки мыши и состояния ввода.
// ============================================================================

#pragma once

#include "Core.h"

namespace Engine {

    // --- Кнопки мыши ---
    enum class MouseCode
    {
        Button0     = 0,
        Button1     = 1,
        Button2     = 2,
        Button3     = 3,
        Button4     = 4,
        Button5     = 5,
        Button6     = 6,
        Button7     = 7,
        ButtonLast  = Button7,
        ButtonLeft  = Button0,
        ButtonRight = Button1,
        ButtonMiddle = Button2
    };

    // --- Состояние ввода ---
    class ROSE_API Input
    {
    public:
        // Проверка нажатия клавиши
        static bool IsKeyPressed(KeyCode key);

        // Проверка отпускания клавиши
        static bool IsKeyReleased(KeyCode key);

        // Получение состояния клавиши
        static bool IsKeyDown(KeyCode key);

        // Проверка кнопки мыши
        static bool IsMouseButtonDown(MouseCode button);

        // Позиция мыши
        static Vec2 GetMousePosition();

        // Смещение мыши (delta)
        static Vec2 GetMouseDelta();

        // Позиция скролла
        static Vec2 GetScrollOffset();
    };

} // namespace Engine
