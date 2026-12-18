// ============================================================================
// Buffer.cpp — Реализация буферов (OpenGL)
// ============================================================================

#include "Buffer.h"
#include "core/Log.h"
#include <glad/gl.h>

namespace Engine {

    // --- Конкретная реализация для OpenGL ---
    class OpenGLBuffer : public Buffer
    {
    public:
        OpenGLBuffer(BufferType type);
        ~OpenGLBuffer() override;

        void Bind()    const override;
        void Unbind()  const override;
        void SetData(const void* data, uint32_t size, uint32_t usage = 0) override;
        void GetData(void* data, uint32_t size) const override;

    private:
        uint32_t m_GLTarget;
    };

    // ========================================================================
    // Конструктор
    // ========================================================================

    OpenGLBuffer::OpenGLBuffer(BufferType type)
    {
        switch (type)
        {
            case BufferType::VertexBuffer:
                m_GLTarget = GL_ARRAY_BUFFER;
                break;
            case BufferType::IndexBuffer:
                m_GLTarget = GL_ELEMENT_ARRAY_BUFFER;
                break;
            case BufferType::UniformBuffer:
                m_GLTarget = GL_UNIFORM_BUFFER;
                break;
            case BufferType::StorageBuffer:
                m_GLTarget = GL_SHADER_STORAGE_BUFFER;
                break;
            default:
                m_GLTarget = GL_ARRAY_BUFFER;
                break;
        }
        glGenBuffers(1, &m_RenderID);
        CORE_INFO("Создан буфер: {0} (type={1})", m_RenderID,
            type == BufferType::VertexBuffer ? "VBO" : "IBO");
    }

    OpenGLBuffer::~OpenGLBuffer()
    {
        if (m_RenderID != 0)
        {
            glDeleteBuffers(1, &m_RenderID);
            m_RenderID = 0;
        }
    }

    // ========================================================================
    // Bind / Unbind
    // ========================================================================

    void OpenGLBuffer::Bind() const
    {
        glBindBuffer(m_GLTarget, m_RenderID);
    }

    void OpenGLBuffer::Unbind() const
    {
        glBindBuffer(m_GLTarget, 0);
    }

    // ========================================================================
    // SetData / GetData
    // ========================================================================

    void OpenGLBuffer::SetData(
        const void* data,
        uint32_t size,
        uint32_t usage
    )
    {
        Bind();
        glBufferData(m_GLTarget, size, data, usage);
    }

    void OpenGLBuffer::GetData(void* data, uint32_t size) const
    {
        Bind();
        glGetBufferSubData(m_GLTarget, 0, size, data);
    }

    // ========================================================================
    // Фабрика
    // ========================================================================

    std::unique_ptr<Buffer> Buffer::Create(BufferType type)
    {
        return std::make_unique<OpenGLBuffer>(type);
    }

} // namespace Engine
