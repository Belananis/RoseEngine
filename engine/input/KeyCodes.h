// ============================================================================
// KeyCodes.h — Маппинг клавиш клавиатуры
// ============================================================================
// Определяет все клавиши, поддерживаемые движком.
// Использует значения GLFW для совместимости.
// ============================================================================

#pragma once

#include "Core.h"

namespace Engine {

    // --- Клавиши клавиатуры ---
    enum class KeyCode
    {
        // Символьные клавиши
        Space         = 32,
        Apostrophe    = 39, // '
        Comma         = 44, // ,
        Minus         = 45, // -
        Period        = 46, // .
        Slash         = 47, // /
        Digit0        = 48,
        Digit1        = 49,
        Digit2        = 50,
        Digit3        = 51,
        Digit4        = 52,
        Digit5        = 53,
        Digit6        = 54,
        Digit7        = 55,
        Digit8        = 56,
        Digit9        = 57,
        Semicolon     = 59,
        Equal         = 61, // =
        A             = 65,
        B             = 66,
        C             = 67,
        D             = 68,
        E             = 69,
        F             = 70,
        G             = 71,
        H             = 72,
        I             = 73,
        J             = 74,
        K             = 75,
        L             = 76,
        M             = 77,
        N             = 78,
        O             = 79,
        P             = 80,
        Q             = 81,
        R             = 82,
        S             = 83,
        T             = 84,
        U             = 85,
        V             = 86,
        W             = 87,
        X             = 88,
        Y             = 89,
        Z             = 90,
        LeftBracket   = 91,
        Backslash     = 92,
        RightBracket  = 93,
        GraveAccent   = 96,

        // Функциональные
        Escape          = 256,
        Enter           = 257,
        Tab             = 258,
        Backspace       = 259,
        Insert          = 260,
        Delete          = 261,
        Right           = 262,
        Left            = 263,
        Down            = 264,
        Up              = 265,
        PageUp          = 266,
        PageDown        = 267,
        Home            = 268,
        End             = 269,
        CapsLock        = 280,
        ScrollLock      = 281,
        NumLock         = 282,
        PrintScreen     = 283,
        Pause           = 284,
        F1              = 290,
        F2              = 291,
        F3              = 292,
        F4              = 293,
        F5              = 294,
        F6              = 295,
        F7              = 296,
        F8              = 297,
        F9              = 298,
        F10             = 299,
        F11             = 300,
        F12             = 301,
        F13             = 302,
        F14             = 303,
        F15             = 304,
        F16             = 305,
        F17             = 306,
        F18             = 307,
        F19             = 308,
        F20             = 309,
        F21             = 310,
        F22             = 311,
        F23             = 312,
        F24             = 313,
        F25             = 314,

        // Цифровой блок
        KP0             = 320,
        KP1             = 321,
        KP2             = 322,
        KP3             = 323,
        KP4             = 324,
        KP5             = 325,
        KP6             = 326,
        KP7             = 327,
        KP8             = 328,
        KP9             = 329,
        KPDecimal       = 330,
        KPDivide        = 331,
        KPMultiply      = 332,
        KPSubtract      = 333,
        KPAdd           = 334,
        KPEnter         = 335,
        KPEqual         = 336,

        // Модификаторы
        LeftShift       = 340,
        LeftControl     = 341,
        LeftAlt         = 342,
        LeftSuper       = 343,
        RightShift      = 344,
        RightControl    = 345,
        RightAlt        = 346,
        RightSuper      = 347,
        Menu            = 348
    };

    // --- Преобразование в строку ---
    inline const char* KeyCodeToString(KeyCode key)
    {
        switch (key)
        {
            case KeyCode::Space:        return "Space";
            case KeyCode::Enter:        return "Enter";
            case KeyCode::Tab:          return "Tab";
            case KeyCode::Backspace:    return "Backspace";
            case KeyCode::Escape:       return "Escape";
            case KeyCode::Left:         return "Left";
            case KeyCode::Right:        return "Right";
            case KeyCode::Up:           return "Up";
            case KeyCode::Down:         return "Down";
            case KeyCode::A:            return "A";
            case KeyCode::B:            return "B";
            case KeyCode::C:            return "C";
            case KeyCode::D:            return "D";
            case KeyCode::E:            return "E";
            case KeyCode::F:            return "F";
            case KeyCode::G:            return "G";
            case KeyCode::H:            return "H";
            case KeyCode::I:            return "I";
            case KeyCode::J:            return "J";
            case KeyCode::K:            return "K";
            case KeyCode::L:            return "L";
            case KeyCode::M:            return "M";
            case KeyCode::N:            return "N";
            case KeyCode::O:            return "O";
            case KeyCode::P:            return "P";
            case KeyCode::Q:            return "Q";
            case KeyCode::R:            return "R";
            case KeyCode::S:            return "S";
            case KeyCode::T:            return "T";
            case KeyCode::U:            return "U";
            case KeyCode::V:            return "V";
            case KeyCode::W:            return "W";
            case KeyCode::X:            return "X";
            case KeyCode::Y:            return "Y";
            case KeyCode::Z:            return "Z";
            case KeyCode::F1:           return "F1";
            case KeyCode::F2:           return "F2";
            case KeyCode::F3:           return "F3";
            case KeyCode::F4:           return "F4";
            case KeyCode::F5:           return "F5";
            case KeyCode::F6:           return "F6";
            case KeyCode::F7:           return "F7";
            case KeyCode::F8:           return "F8";
            case KeyCode::F9:           return "F9";
            case KeyCode::F10:          return "F10";
            case KeyCode::F11:          return "F11";
            case KeyCode::F12:          return "F12";
            case KeyCode::LeftControl:  return "LeftControl";
            case KeyCode::RightControl: return "RightControl";
            case KeyCode::LeftShift:    return "LeftShift";
            case KeyCode::RightShift:   return "RightShift";
            case KeyCode::LeftAlt:      return "LeftAlt";
            case KeyCode::RightAlt:     return "RightAlt";
            default:                    return "Unknown";
        }
    }

} // namespace Engine
