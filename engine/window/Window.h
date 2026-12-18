// ============================================================================
// Window.h — Интерфейс окна
// ============================================================================
// Абстрактный базовый класс для управления окном приложения.
// Определяет интерфейс, который реализуют конкретные бэкенды (GLFW, Win32).
// ============================================================================

#pragma once

#include "Core.h"
#include "event/Event.h"
#include <string>
#include <functional>

namespace Engine {

    // --- Структура размеров окна ---
    struct WindowProps
    {
        std::string title;
        uint32_t width;
        uint32_t height;

        WindowProps(
            const std::string& title_ = "Rose Engine Window",
            uint32_t width_ = 1280,
            uint32_t height_ = 720
        ) : title(title_), width(width_), height(height_) {}
    };

    // --- Абстрактный класс окна ---
    class ROSE_API Window
    {
    public:
        using RenderCallback = std::function<void()>;
        using EventCallback  = std::function<void(Event&)>;

        virtual ~Window() = default;

        // Обновление (swap buffers, poll events)
        virtual void Update() = 0;

        // Swap buffers
        virtual void SwapBuffers() = 0;

        // Получение размеров
        virtual uint32_t GetWidth()  const = 0;
        virtual uint32_t GetHeight() const = 0;

        // Установка размера
        virtual void SetWidth(uint32_t width) = 0;
        virtual void SetHeight(uint32_t height) = 0;

        // Установка заголовка
        virtual void SetTitle(const std::string& title) = 0;

        // Блокировка курсора (для FPS-камеры)
        virtual void SetCursorLock(bool locked) = 0;

        // Получение позиции мыши
        virtual Vec2 GetMousePosition() = 0;

        // Установка callback на событие
        virtual void SetEventCallback(const EventCallback& callback) = 0;

        // Установка callback на рендер
        virtual void SetRenderCallback(const RenderCallback& callback) = 0;

        // Инициализировано ли окно
        virtual bool IsInitialized() const = 0;

        // Закрыто ли окно
        virtual bool IsClosed() const = 0;

        // Создать окно с пропсами
        static Window* Create(const WindowProps& props = WindowProps());
    };

} // namespace Engine
