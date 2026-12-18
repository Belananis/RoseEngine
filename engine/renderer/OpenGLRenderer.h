// ============================================================================
// OpenGLRenderer.h — OpenGL бэкенд рендерера
// ============================================================================
// Полная реализация рендерера на OpenGL 3.3 Core Profile.
// Управляет:
//   - Шейдерами (2D quad, texture, line)
//   - Vertex Array Object (VAO)
//   - Vertex Buffer Object (VBO)
//   - Индексным буфером (IBO)
//   - Batch-рендерингом 2D-объектов
// ============================================================================

#pragma once

#include "Renderer.h"
#include "Shader.h"
#include "VertexArray.h"
#include "Buffer.h"
#include "Texture.h"
#include "math/Mat4.h"
#include <vector>

namespace Engine {

    class ROSE_API OpenGLRenderer : public Renderer
    {
    public:
        OpenGLRenderer(const RendererConfig& config);
        ~OpenGLRenderer() override;

        // Интерфейс рендерера
        void Initialize() override;
        void Clear(float r, float g, float b, float a) override;
        void BeginScene(const Mat4& view, const Mat4& projection) override;
        void EndScene() override;

        void DrawQuad(const Rectangle2D& rect) override;
        void DrawLine(const Line2D& line) override;
        void DrawCircle(const Circle2D& circle) override;
        void DrawTexture(uint32_t textureID, const Rectangle2D& rect, const Color* tint) override;
        void DrawVertices(const void* vertices, uint32_t vertexCount, uint32_t stride,
                          const void* indices, uint32_t indexCount) override;

        void SetShader(void* shader) override;
        void SetUniformFloat(const std::string& name, float value) override;
        void SetUniformVec2(const std::string& name, const Vec2& value) override;
        void SetUniformVec3(const std::string& name, const Vec3& value) override;
        void SetUniformVec4(const std::string& name, const Color& value) override;
        void SetUniformMat4(const std::string& name, const Mat4& value) override;
        void SetUniformIntArray(const std::string& name, const int* values, int count) override;

        uint32_t GetWidth()  const override { return m_Width; }
        uint32_t GetHeight() const override { return m_Height; }

        // Получение шейдеров
        Shader& GetQuadShader()    { return *m_QuadShader; }
        Shader& GetTextureShader() { return *m_TextureShader; }
        Shader& GetLineShader()    { return *m_LineShader; }

        // Получение VAO
        VertexArray& GetQuadVAO()    { return *m_QuadVAO; }
        VertexArray& GetLineVAO()    { return *m_LineVAO; }
        VertexArray& GetCircleVAO()  { return *m_CircleVAO; }

    private:
        // Генерация вершин для 2D-квадрата
        void GenerateQuadVertices(const Rectangle2D& rect);

        // Генерация вершин для линии
        void GenerateLineVertices(const Line2D& line);

        // Генерация вершин для круга
        void GenerateCircleVertices(const Circle2D& circle);

        // Финальная отправка batch-данных
        void Flush();

        // Конфигурация
        RendererConfig m_Config;

        // Размеры
        uint32_t m_Width;
        uint32_t m_Height;

        // Шейдеры
        std::unique_ptr<Shader>    m_QuadShader;
        std::unique_ptr<Shader>    m_TextureShader;
        std::unique_ptr<Shader>    m_LineShader;

        // VAO
        std::unique_ptr<VertexArray> m_QuadVAO;
        std::unique_ptr<VertexArray> m_LineVAO;
        std::unique_ptr<VertexArray> m_CircleVAO;

        // Буферы
        std::unique_ptr<Buffer> m_VertexBuffer;
        std::unique_ptr<Buffer> m_IndexBuffer;

        // Batch-данные
        struct BatchVertex
        {
            Vec2 position;
            Vec2 texCoord;
            Color color;
            float texIndex = 0.0f;
            float tintStrength = 1.0f;
        };

        std::vector<BatchVertex> m_QuadVertices;
        std::vector<uint32_t>    m_QuadIndices;
        uint32_t m_QuadVertexCount = 0;
        uint32_t m_QuadIndexCount = 0;

        // Матрицы сцены
        Mat4 m_CurrentView;
        Mat4 m_CurrentProjection;

        // Текущий шейдер
        Shader* m_CurrentShader = nullptr;

        // Счётчик кадров
        uint32_t m_FrameCount = 0;
    };

} // namespace Engine
