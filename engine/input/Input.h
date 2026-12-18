// ============================================================================
// Input.h — Заголовочный файл-обёртка для системы ввода
// ============================================================================
// Включает все заголовочные файлы ввода.
// ============================================================================

#pragma once

#include "KeyCodes.h"
#include "MouseCodes.h"
#include "InputManager.h"

namespace Engine {

    // --- Утилиты ввода ---
    namespace InputUtils
    {
        // Проверка комбинации клавиш (Ctrl+S, Ctrl+Z и т.д.)
        inline bool IsKeyComboPressed(KeyCode key1, KeyCode key2)
        {
            InputManager& input = InputManager::Get();
            return input.IsKeyDown(key1) && input.IsKeyPressed(key2);
        }

        // Проверка: клавиша нажата + модификатор
        inline bool IsKeyPressedWithModifier(KeyCode key, KeyCode modifier)
        {
            InputManager& input = InputManager::Get();
            return input.IsKeyDown(modifier) && input.IsKeyPressed(key);
        }

        // Получение направления движения из клавиатуры
        inline Vec2 GetMovementInput()
        {
            InputManager& input = InputManager::Get();
            float x = 0.0f, y = 0.0f;

            if (input.IsKeyDown(KeyCode::W) || input.IsKeyDown(KeyCode::Up))    y += 1.0f;
            if (input.IsKeyDown(KeyCode::S) || input.IsKeyDown(KeyCode::Down))  y -= 1.0f;
            if (input.IsKeyDown(KeyCode::A) || input.IsKeyDown(KeyCode::Left))  x -= 1.0f;
            if (input.IsKeyDown(KeyCode::D) || input.IsKeyDown(KeyCode::Right)) x += 1.0f;

            // Нормализация диагонального движения
            float length = std::sqrt(x * x + y * y);
            if (length > 0.0f)
            {
                x /= length;
                y /= length;
            }

            return Vec2(x, y);
        }

        // Проверка: кнопка мыши нажата в этом кадре
        inline bool IsMouseClick(MouseCode button)
        {
            InputManager& input = InputManager::Get();
            return input.IsMouseButtonDown(button) && !input.IsMouseButtonUp(button);
        }
    }

} // namespace Engine
