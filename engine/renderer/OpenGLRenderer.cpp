// ============================================================================
// OpenGLRenderer.cpp — Реализация OpenGL рендерера
// ============================================================================
// Создание шейдеров, буферов и VAO.
// Batch-рендеринг для оптимизации 2D-объектов.
// ============================================================================

#include "OpenGLRenderer.h"
#include "core/Log.h"
#include "glad/gl.h"
#include <iostream>

namespace Engine {

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    OpenGLRenderer::OpenGLRenderer(const RendererConfig& config)
        : m_Config(config), m_Width(1280), m_Height(720)
    {
        CORE_INFO("Создание OpenGL рендерера");
    }

    OpenGLRenderer::~OpenGLRenderer()
    {
        CORE_INFO("Уничтожение OpenGL рендерера");
    }

    // ========================================================================
    // Инициализация
    // ========================================================================

    void OpenGLRenderer::Initialize()
    {
        CORE_INFO("Инициализация OpenGL рендерера...");

        // Включение blending для прозрачности
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_DEPTH_TEST);

        // Настройка глубины
        glDepthFunc(GL_LEQUAL);

        // Создание шейдеров
        m_QuadShader = Shader::Create("resources/shaders/QuadShader.glsl");
        m_TextureShader = Shader::Create("resources/shaders/TextureShader.glsl");
        m_LineShader = Shader::Create("resources/shaders/LineShader.glsl");

        if (!m_QuadShader || !m_TextureShader || !m_LineShader)
        {
            CORE_ERROR("Не удалось создать шейдеры!");
            return;
        }

        // Создание VAO
        m_QuadVAO = VertexArray::Create();
        m_LineVAO = VertexArray::Create();
        m_CircleVAO = VertexArray::Create();

        // Создание VBO
        m_VertexBuffer = Buffer::Create(BufferType::VertexBuffer);
        m_IndexBuffer = Buffer::Create(BufferType::IndexBuffer);

        // Настройка Quad VAO
        SetupQuadVAO();
        SetupLineVAO();
        SetupCircleVAO();

        // Инициализация batch-буферов
        m_QuadVertices.resize(4096); // 1024 quad batch
        m_QuadIndices.resize(4096 * 6);

        CORE_INFO("OpenGL рендерер инициализирован");
    }

    // ========================================================================
    // Настройка VAO
    // ========================================================================

    void OpenGLRenderer::SetupQuadVAO()
    {
        m_QuadVAO->Bind();

        // Вершинный буфер
        m_VertexBuffer->Bind();
        m_VertexBuffer->SetData(
            m_QuadVertices.size() * sizeof(BatchVertex),
            m_QuadVertices.data()
        );

        // Layout: position (2f) + texCoord (2f) + color (4f) + texIndex (1f) + tint (1f)
        // = 10 floats per vertex
        VertexBufferLayout layout = {
            { GL_FLOAT,  2, GL_FALSE },  // position
            { GL_FLOAT,  2, GL_FALSE },  // texCoord
            { GL_FLOAT,  4, GL_FALSE },  // color
            { GL_FLOAT,  1, GL_FALSE },  // texIndex
            { GL_FLOAT,  1, GL_FALSE },  // tintStrength
        };

        m_QuadVAO->SetLayout(layout);
        m_QuadVAO->AddBuffer(*m_VertexBuffer, layout);

        // Индексный буфер
        m_IndexBuffer->Bind();
        m_IndexBuffer->SetData(m_QuadIndices.size() * sizeof(uint32_t), m_QuadIndices.data());

        m_QuadVAO->SetIndexBuffer(*m_IndexBuffer);
    }

    void OpenGLRenderer::SetupLineVAO()
    {
        m_LineVAO->Bind();

        VertexBufferLayout layout = {
            { GL_FLOAT, 2, GL_FALSE },  // position
            { GL_FLOAT, 4, GL_FALSE },  // color
        };

        m_VertexBuffer->Bind();
        m_VertexBuffer->SetData(4 * sizeof(Vec2) + 2 * sizeof(Color), nullptr);

        m_LineVAO->SetLayout(layout);
        m_LineVAO->AddBuffer(*m_VertexBuffer, layout);
    }

    void OpenGLRenderer::SetupCircleVAO()
    {
        m_CircleVAO->Bind();

        VertexBufferLayout layout = {
            { GL_FLOAT, 2, GL_FALSE },
            { GL_FLOAT, 4, GL_FALSE },
        };

        m_VertexBuffer->Bind();
        m_VertexBuffer->SetData(100 * sizeof(Vec2) + sizeof(Color), nullptr);

        m_CircleVAO->SetLayout(layout);
        m_CircleVAO->AddBuffer(*m_VertexBuffer, layout);
    }

    // ========================================================================
    // Очистка / Сцена
    // ========================================================================

    void OpenGLRenderer::Clear(float r, float g, float b, float a)
    {
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void OpenGLRenderer::BeginScene(const Mat4& view, const Mat4& projection)
    {
        m_CurrentView = view;
        m_CurrentProjection = projection;

        // Отправляем матрицы в шейдеры
        m_QuadShader->Bind();
        m_QuadShader->SetUniformMat4("u_View", view);
        m_QuadShader->SetUniformMat4("u_Projection", projection);

        m_TextureShader->Bind();
        m_TextureShader->SetUniformMat4("u_View", view);
        m_TextureShader->SetUniformMat4("u_Projection", projection);

        m_LineShader->Bind();
        m_LineShader->SetUniformMat4("u_View", view);
        m_LineShader->SetUniformMat4("u_Projection", projection);
    }

    void OpenGLRenderer::EndScene()
    {
        Flush();
    }

    // ========================================================================
    // Отрисовка
    // ========================================================================

    void OpenGLRenderer::DrawQuad(const Rectangle2D& rect)
    {
        if (m_QuadVertexCount >= 4096)
            Flush();

        // Генерируем вершины
        float x = rect.position.x;
        float y = rect.position.y;
        float w = rect.size.x;
        float h = rect.size.y;

        float minU = 0.0f, maxU = 1.0f;
        float minV = 0.0f, maxV = 1.0f;

        // Вершины квадрата (против часовой стрелки)
        struct QuadVertex {
            Vec2 pos;
            Vec2 uv;
            Color col;
        };

        QuadVertex vertices[4] = {
            {{x, y},         {minU, maxV}, rect.color},
            {{x + w, y},     {maxU, maxV}, rect.color},
            {{x + w, y + h}, {maxU, minV}, rect.color},
            {{x, y + h},     {minU, minV}, rect.color},
        };

        // Добавляем в batch
        for (int i = 0; i < 4; i++)
        {
            m_QuadVertices[m_QuadVertexCount + i] = BatchVertex{
                vertices[i].pos,
                vertices[i].uv,
                vertices[i].col,
                0.0f,
                1.0f
            };
        }

        // Индексы
        uint32_t baseIndex = m_QuadIndexCount;
        m_QuadIndices[baseIndex + 0] = baseIndex + 0;
        m_QuadIndices[baseIndex + 1] = baseIndex + 1;
        m_QuadIndices[baseIndex + 2] = baseIndex + 2;
        m_QuadIndices[baseIndex + 3] = baseIndex + 0;
        m_QuadIndices[baseIndex + 4] = baseIndex + 2;
        m_QuadIndices[baseIndex + 5] = baseIndex + 3;

        m_QuadVertexCount += 4;
        m_QuadIndexCount += 6;
    }

    void OpenGLRenderer::DrawLine(const Line2D& line)
    {
        // Отрисовка линии (упрощённо)
        // TODO: добавить в batch
    }

    void OpenGLRenderer::DrawCircle(const Circle2D& circle)
    {
        // Отрисовка круга (упрощённо)
        // TODO: добавить в batch
    }

    void OpenGLRenderer::DrawTexture(
        uint32_t textureID,
        const Rectangle2D& rect,
        const Color* tint
    )
    {
        Color color = tint ? *tint : Color::White();

        if (m_QuadVertexCount >= 4096)
            Flush();

        float x = rect.position.x;
        float y = rect.position.y;
        float w = rect.size.x;
        float h = rect.size.y;

        // Добавляем вершины с UV-координатами текстуры
        struct TexVertex {
            Vec2 pos;
            Vec2 uv;
            Color col;
        };

        TexVertex vertices[4] = {
            {{x, y},         {0.0f, 1.0f}, color},
            {{x + w, y},     {1.0f, 1.0f}, color},
            {{x + w, y + h}, {1.0f, 0.0f}, color},
            {{x, y + h},     {0.0f, 0.0f}, color},
        };

        for (int i = 0; i < 4; i++)
        {
            m_QuadVertices[m_QuadVertexCount + i] = BatchVertex{
                vertices[i].pos,
                vertices[i].uv,
                vertices[i].col,
                static_cast<float>(textureID),
                1.0f
            };
        }

        uint32_t baseIndex = m_QuadIndexCount;
        m_QuadIndices[baseIndex + 0] = baseIndex + 0;
        m_QuadIndices[baseIndex + 1] = baseIndex + 1;
        m_QuadIndices[baseIndex + 2] = baseIndex + 2;
        m_QuadIndices[baseIndex + 3] = baseIndex + 0;
        m_QuadIndices[baseIndex + 4] = baseIndex + 2;
        m_QuadIndices[baseIndex + 5] = baseIndex + 3;

        m_QuadVertexCount += 4;
        m_QuadIndexCount += 6;
    }

    // ========================================================================
    // Flush
    // ========================================================================

    void OpenGLRenderer::Flush()
    {
        if (m_QuadVertexCount == 0)
            return;

        // Обновляем VBO
        m_VertexBuffer->Bind();
        m_VertexBuffer->SetData(
            m_QuadVertexCount * sizeof(BatchVertex),
            m_QuadVertices.data()
        );

        // Обновляем IBO
        m_IndexBuffer->Bind();
        m_IndexBuffer->SetData(
            m_QuadIndexCount * sizeof(uint32_t),
            m_QuadIndices.data()
        );

        // Отрисовка
        m_QuadVAO->Bind();
        m_QuadShader->Bind();
        glDrawElements(GL_TRIANGLES, m_QuadIndexCount, GL_UNSIGNED_INT, nullptr);

        // Сброс batch
        m_QuadVertexCount = 0;
        m_QuadIndexCount = 0;

        m_FrameCount++;
    }

    // ========================================================================
    // Uniforms
    // ========================================================================

    void OpenGLRenderer::SetShader(void* shader)
    {
        m_CurrentShader = static_cast<Shader*>(shader);
        if (m_CurrentShader)
            m_CurrentShader->Bind();
    }

    void OpenGLRenderer::SetUniformFloat(const std::string& name, float value)
    {
        if (m_CurrentShader)
            m_CurrentShader->SetUniformFloat(name, value);
    }

    void OpenGLRenderer::SetUniformVec2(const std::string& name, const Vec2& value)
    {
        if (m_CurrentShader)
            m_CurrentShader->SetUniformVec2(name, value);
    }

    void OpenGLRenderer::SetUniformVec3(const std::string& name, const Vec3& value)
    {
        if (m_CurrentShader)
            m_CurrentShader->SetUniformVec3(name, value);
    }

    void OpenGLRenderer::SetUniformVec4(const std::string& name, const Color& value)
    {
        if (m_CurrentShader)
            m_CurrentShader->SetUniformVec4(name, value);
    }

    void OpenGLRenderer::SetUniformMat4(const std::string& name, const Mat4& value)
    {
        if (m_CurrentShader)
            m_CurrentShader->SetUniformMat4(name, value);
    }

    void OpenGLRenderer::SetUniformIntArray(const std::string& name, const int* values, int count)
    {
        if (m_CurrentShader)
            m_CurrentShader->SetUniformIntArray(name, values, count);
    }

    void OpenGLRenderer::DrawVertices(
        const void* /*vertices*/,
        uint32_t /*vertexCount*/,
        uint32_t /*stride*/,
        const void* /*indices*/,
        uint32_t /*indexCount*/
    )
    {
        // TODO: реализация
    }

} // namespace Engine
