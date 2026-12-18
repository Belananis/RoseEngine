// ============================================================================
// EventLoop.cpp — Реализация цикла событий
// ============================================================================

#include "EventLoop.h"
#include "core/Log.h"

namespace Engine {

    EventLoop::EventLoop()
    {
        CORE_INFO("EventLoop инициализирован");
    }

    EventLoop::~EventLoop()
    {
        // Очистка очереди
        while (!m_EventQueue.empty())
        {
            delete m_EventQueue.front();
            m_EventQueue.pop();
        }
        CORE_INFO("EventLoop завершён");
    }

    void EventLoop::Post(Event& event)
    {
        std::lock_guard<std::mutex> lock(m_Mutex);
        // Копируем событие в кучу
        Event* copy = nullptr;

        // Создаём копию через virtual clone (если реализован)
        // Для простоты — передаём указатель
        m_EventQueue.push(&event);
    }

    void EventLoop::Poll()
    {
        std::lock_guard<std::mutex> lock(m_Mutex);

        while (!m_EventQueue.empty())
        {
            Event* event = m_EventQueue.front();
            m_EventQueue.pop();

            // Диспетчеризация
            for (auto& handler : m_EventHandlers)
            {
                if (handler(*event))
                {
                    // Событие обработано
                    break;
                }
            }

            delete event;
        }
    }

    void EventLoop::OnEvent(EventHandler handler)
    {
        m_EventHandlers.push_back(handler);
    }

    bool EventLoop::HasEvents() const
    {
        return !m_EventQueue.empty();
    }

    size_t EventLoop::GetEventCount() const
    {
        return m_EventQueue.size();
    }

} // namespace Engine
