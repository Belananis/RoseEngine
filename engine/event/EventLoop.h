// ============================================================================
// EventLoop.h — Цикл обработки событий
// ============================================================================
// Управляет очередью событий и их диспетчеризацией.
// ============================================================================

#pragma once

#include "Event.h"
#include <vector>
#include <functional>
#include <queue>
#include <mutex>

namespace Engine {

    class ROSE_API EventLoop
    {
    public:
        EventLoop();
        ~EventLoop();

        // Добавить событие в очередь
        void Post(Event& event);

        // Диспетчеризация всех событий в очереди
        void Poll();

        // Обработчик события
        using EventHandler = std::function<bool(Event&)>;

        // Регистрация обработчика
        void OnEvent(EventHandler handler);

        // Проверка, есть ли события в очереди
        bool HasEvents() const;

        // Получение количества событий
        size_t GetEventCount() const;

    private:
        std::queue<Event*> m_EventQueue;
        std::vector<EventHandler> m_EventHandlers;
        std::mutex m_Mutex;
    };

} // namespace Engine
