// ============================================================================
// Event.h — Базовый класс событий
// ============================================================================
// Иерархия событий для системы обработки событий движка.
// Все события наследуются от базового класса Event.
// ============================================================================

#pragma once

#include "Core.h"
#include <string>
#include <sstream>

namespace Engine {

    // --- Перечисление категорий событий ---
    enum class EventCategory
    {
        None        = 0,
        Application = (1 << 0),
        Input       = (1 << 1),
        Keyboard    = (1 << 2),
        Mouse       = (1 << 3),
        MouseScroll = (1 << 4),
        Render      = (1 << 5)
    };

    // --- Битовые операторы для категорий ---
    inline EventCategory operator|(EventCategory a, EventCategory b)
    {
        return static_cast<EventCategory>(
            static_cast<uint32_t>(a) | static_cast<uint32_t>(b)
        );
    }

    inline EventCategory operator&(EventCategory a, EventCategory b)
    {
        return static_cast<EventCategory>(
            static_cast<uint32_t>(a) & static_cast<uint32_t>(b)
        );
    }

    // --- Базовый класс события ---
    class ROSE_API Event
    {
    public:
        virtual ~Event() = default;

        // Обработано ли событие
        bool IsHandled() const { return m_Handled; }

        // Установить как обработанное
        void SetHandled() { m_Handled = true; }

        // Получить категорию события
        virtual EventCategory GetCategoryFlags() const = 0;

        // Строковое представление события
        virtual std::string ToString() const
        {
            std::ostringstream oss;
            oss << "Event";
            return oss.str();
        }

        // Хэш для хранения в контейнерах
        struct Hash
        {
            std::size_t operator()(const Event& e) const
            {
                return std::hash<std::string>()(e.ToString());
            }
        };

    protected:
        bool m_Handled = false;
    };

    // --- Макрос для определения категории в наследниках ---
    #define EVENT_CLASS_TYPE(type) \
        virtual EventCategory GetCategoryFlags() const override { \
            return EventCategory::None; \
        } \
        static EventCategory GetStaticCategory() { return EventCategory::None; } \
        virtual std::string ToString() const override { return #type; }

    #define EVENT_CLASS_CATEGORY(cat) \
        virtual EventCategory GetCategoryFlags() const override { return cat; }

    // --- Событие закрытия окна ---
    class EventClose : public Event
    {
    public:
        EVENT_CLASS_TYPE(EventClose);
        EVENT_CLASS_CATEGORY(EventCategory::Application);
    };

    // --- Событие изменения размера ---
    class EventResize : public Event
    {
    public:
        uint32_t Width, Height;

        EventResize(uint32_t width, uint32_t height)
            : Width(width), Height(height) {}

        EVENT_CLASS_TYPE(EventResize);
        EVENT_CLASS_CATEGORY(EventCategory::Application);

        std::string ToString() const override
        {
            std::ostringstream oss;
            oss << "EventResize: " << Width << "x" << Height;
            return oss.str();
        }
    };

    // --- Базовое событие клавиатуры ---
    class EventKeyboard : public Event
    {
    public:
        int KeyCode;
        int Modifiers; // GLFW mods (Shift, Ctrl, Alt)

        EventKeyboard(int key, int mods = 0)
            : KeyCode(key), Modifiers(mods) {}

        int GetModifiers() const { return Modifiers; }
        bool IsShift() const { return Modifiers & 0x0001; }
        bool IsControl() const { return Modifiers & 0x0002; }
        bool IsAlt() const { return Modifiers & 0x0004; }
        bool IsSuper() const { return Modifiers & 0x0008; }
    };

    // --- Нажатие клавиши ---
    class EventKeyPress : public EventKeyboard
    {
    public:
        int RepeatCount;

        EventKeyPress(int key, int mods = 0, int repeat = 1)
            : EventKeyboard(key, mods), RepeatCount(repeat) {}

        EVENT_CLASS_TYPE(EventKeyPress);
        EVENT_CLASS_CATEGORY(EventCategory::Keyboard | EventCategory::Input);

        std::string ToString() const override
        {
            std::ostringstream oss;
            oss << "EventKeyPress: key=" << KeyCode
                << " repeats=" << RepeatCount;
            return oss.str();
        }
    };

    // --- Отпускание клавиши ---
    class EventKeyRelease : public EventKeyboard
    {
    public:
        EventKeyRelease(int key, int mods = 0)
            : EventKeyboard(key, mods) {}

        EVENT_CLASS_TYPE(EventKeyRelease);
        EVENT_CLASS_CATEGORY(EventCategory::Keyboard | EventCategory::Input);

        std::string ToString() const override
        {
            std::ostringstream oss;
            oss << "EventKeyRelease: key=" << KeyCode;
            return oss.str();
        }
    };

    // --- Базовое событие мыши ---
    class EventMouse : public Event
    {
    public:
        float X, Y;

        EventMouse(float x, float y) : X(x), Y(y) {}

        float GetX() const { return X; }
        float GetY() const { return Y; }
        Vec2 GetPosition() const { return Vec2(X, Y); }
    };

    // --- Движение мыши ---
    class EventMouseMove : public EventMouse
    {
    public:
        EventMouseMove(float x, float y) : EventMouse(x, y) {}

        EVENT_CLASS_TYPE(EventMouseMove);
        EVENT_CLASS_CATEGORY(EventCategory::Mouse | EventCategory::Input);

        std::string ToString() const override
        {
            std::ostringstream oss;
            oss << "EventMouseMove: (" << X << ", " << Y << ")";
            return oss.str();
        }
    };

    // --- Нажатие кнопки мыши ---
    class EventMouseButtonDown : public EventMouse
    {
    public:
        int Button;

        EventMouseButtonDown(int button, float x, float y)
            : EventMouse(x, y), Button(button) {}

        int GetButton() const { return Button; }

        EVENT_CLASS_TYPE(EventMouseButtonDown);
        EVENT_CLASS_CATEGORY(EventCategory::Mouse | EventCategory::Input);

        std::string ToString() const override
        {
            std::ostringstream oss;
            oss << "EventMouseButtonDown: button=" << Button
                << " pos=(" << X << ", " << Y << ")";
            return oss.str();
        }
    };

    // --- Отпускание кнопки мыши ---
    class MouseButtonUp : public EventMouse
    {
    public:
        int Button;

        MouseButtonUp(int button, float x, float y)
            : EventMouse(x, y), Button(button) {}

        int GetButton() const { return Button; }

        EVENT_CLASS_TYPE(MouseButtonUp);
        EVENT_CLASS_CATEGORY(EventCategory::Mouse | EventCategory::Input);

        std::string ToString() const override
        {
            std::ostringstream oss;
            oss << "MouseButtonUp: button=" << Button
                << " pos=(" << X << ", " << Y << ")";
            return oss.str();
        }
    };

    // --- Скролл мыши ---
    class EventMouseScroll : public Event
    {
    public:
        float XOffset, YOffset;

        EventMouseScroll(float x, float y) : XOffset(x), YOffset(y) {}

        float GetXOffset() const { return XOffset; }
        float GetYOffset() const { return YOffset; }

        EVENT_CLASS_TYPE(EventMouseScroll);
        EVENT_CLASS_CATEGORY(EventCategory::MouseScroll | EventCategory::Mouse | EventCategory::Input);

        std::string ToString() const override
        {
            std::ostringstream oss;
            oss << "EventMouseScroll: (" << XOffset << ", " << YOffset << ")";
            return oss.str();
        }
    };

} // namespace Engine
