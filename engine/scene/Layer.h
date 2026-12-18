// ============================================================================
// Layer.h — Базовый слой (scene layer)
// ============================================================================
// Слой — абстракция для организации сущностей по категориям.
// Например: gameplay layer, UI layer, physics layer.
// ============================================================================

#pragma once

#include "Scene.h"
#include "core/Core.h"
#include <string>

namespace Engine {

    class ROSE_API Layer
    {
    public:
        Layer(const std::string& name = "Layer");
        virtual ~Layer();

        // Вызывается при добавлении слоя в стек
        virtual void OnAttach() {}

        // Вызывается при удалении слоя из стека
        virtual void OnDetach() {}

        // Вызывается каждый кадр
        virtual void OnUpdate(float deltaTime) {}

        // Вызывается при рендеринге
        virtual void OnRender() {}

        // Обработка событий
        virtual void OnEvent(Event& event) {}

        // Получение имени
        const std::string& GetName() const { return m_Name; }

    protected:
        std::string m_Name;
    };

} // namespace Engine
