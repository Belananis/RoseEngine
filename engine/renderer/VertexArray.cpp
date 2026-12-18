// ============================================================================
// VertexArray.cpp — Реализация VAO
// ============================================================================

#include "VertexArray.h"
#include "Buffer.h"
#include "core/Log.h"
#include <glad/gl.h>

namespace Engine {

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    VertexArray::VertexArray()
    {
        glGenVertexArrays(1, &m_RenderID);
        CORE_INFO("Создан VAO: {0}", m_RenderID);
    }

    VertexArray::~VertexArray()
    {
        if (m_RenderID != 0)
        {
            glDeleteVertexArrays(1, &m_RenderID);
            CORE_INFO("VAO удалён: {0}", m_RenderID);
        }
    }

    // ========================================================================
    // Bind / Unbind
    // ========================================================================

    void VertexArray::Bind() const
    {
        glBindVertexArray(m_RenderID);
    }

    void VertexArray::Unbind() const
    {
        glBindVertexArray(0);
    }

    // ========================================================================
    // Layout
    // ========================================================================

    void VertexArray::SetLayout(const VertexBufferLayout& layout)
    {
        m_Layout = layout;
    }

    // ========================================================================
    // Добавление буфера
    // ========================================================================

    void VertexArray::AddBuffer(
        const Buffer& buffer,
        const VertexBufferLayout& layout
    )
    {
        Bind();
        buffer.Bind();

        const auto& elements = layout.GetElements();
        unsigned int offset = 0;

        for (unsigned int i = 0; i < elements.size(); i++)
        {
            const auto& elem = elements[i];

            glEnableVertexAttribArray(i);
            glVertexAttribPointer(
                i,
                elem.count,
                elem.type,
                elem.normalized,
                layout.GetStride(),
                reinterpret_cast<const void*>(offset)
            );

            offset += elem.count * 4; // sizeof(float) = 4
        }
    }

    void VertexArray::SetIndexBuffer(const Buffer& buffer)
    {
        Bind();
        buffer.Bind();
    }

    // ========================================================================
    // Фабрика
    // ========================================================================

    std::unique_ptr<VertexArray> VertexArray::Create()
    {
        return std::make_unique<VertexArray>();
    }

} // namespace Engine
