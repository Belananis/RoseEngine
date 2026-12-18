// ============================================================================
// VertexArray.h — Vertex Array Object (VAO)
// ============================================================================
// Управление VAO, VBO и layout-ами вершин.
// ============================================================================

#pragma once

#include "Core.h"
#include "Buffer.h"
#include <vector>
#include <functional>

namespace Engine {

    // --- Описание атрибута вершины ---
    struct VertexBufferElement
    {
        unsigned int type;      // GL_FLOAT, GL_INT, GL_UNSIGNED_INT
        unsigned int count;     // количество компонентов (1-4)
        bool normalized;        // нормализовать ли значения

        unsigned int GetStride() const
        {
            switch (type)
            {
                case GL_FLOAT:   return count * 4;
                case GL_INT:     return count * 4;
                case GL_UNSIGNED_INT: return count * 4;
                case GL_BYTE:    return count * 1;
                default:         return 0;
            }
        }
    };

    // --- Layout вершин ---
    class VertexBufferLayout
    {
    public:
        VertexBufferLayout() : m_Stride(0) {}

        template<typename T>
        void Push(unsigned int count)
        {
            static_assert(std::is_same<T, float>::value ||
                          std::is_same<T, int>::value ||
                          std::is_same<T, unsigned int>::value,
                          "Unsupported vertex type");

            unsigned int glType;
            if constexpr (std::is_same<T, float>::value)
                glType = GL_FLOAT;
            else if constexpr (std::is_same<T, int>::value)
                glType = GL_INT;
            else
                glType = GL_UNSIGNED_INT;

            m_Elements.push_back({ glType, count, GL_FALSE });
            m_Stride += count * sizeof(T);
        }

        const std::vector<VertexBufferElement>& GetElements() const { return m_Elements; }
        unsigned int GetStride() const { return m_Stride; }

    private:
        std::vector<VertexBufferElement> m_Elements;
        unsigned int m_Stride;
    };

    // --- VAO ---
    class ROSE_API VertexArray
    {
    public:
        VertexArray();
        ~VertexArray();

        void Bind()    const;
        void Unbind()  const;

        void SetLayout(const VertexBufferLayout& layout);
        const VertexBufferLayout& GetLayout() const { return m_Layout; }

        void AddBuffer(const Buffer& buffer, const VertexBufferLayout& layout);
        void SetIndexBuffer(const Buffer& buffer);

        uint32_t GetID() const { return m_RenderID; }

        // Фабричная функция
        static std::unique_ptr<VertexArray> Create();
    };

} // namespace Engine
