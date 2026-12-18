// ============================================================================
// Buffer.h — Vertex / Index / Shader буферы
// ============================================================================
// Абстрактный класс Buffer с реализациями для VBO и EBO.
// ============================================================================

#pragma once

#include "Core.h"

namespace Engine {

    // --- Типы буферов ---
    enum class BufferType
    {
        VertexBuffer,
        IndexBuffer,
        UniformBuffer,
        StorageBuffer
    };

    // --- Абстрактный буфер ---
    class ROSE_API Buffer
    {
    public:
        virtual ~Buffer() = default;

        virtual void Bind()    const = 0;
        virtual void Unbind()  const = 0;

        virtual void SetData(
            const void* data,
            uint32_t size,
            uint32_t usage = 0
        ) = 0;

        virtual void GetData(void* data, uint32_t size) const = 0;

        uint32_t GetID() const { return m_RenderID; }

        // Фабричная функция
        static std::unique_ptr<Buffer> Create(
            BufferType type = BufferType::VertexBuffer
        );
    };

} // namespace Engine
