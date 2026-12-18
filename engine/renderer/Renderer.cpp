// ============================================================================
// Renderer.cpp — Реализация статического рендерера
// ============================================================================
// Статический рендерер предоставляет простой API для отрисовки без
// необходимости явно передавать рендерер в каждый вызов.
// ============================================================================

#include "Renderer.h"
#include "OpenGLRenderer.h"
#include "window/Window.h"

namespace Engine {

    // ========================================================================
    // Статический рендерер
    // ========================================================================

    Renderer& StaticRenderer::GetRenderer()
    {
        // Получаем рендерер из текущего окна
        // (в реальной реализации — через глобальный менеджер)
        static Renderer* s_Renderer = nullptr;
        if (!s_Renderer)
        {
            // Заглушка — в реальной реализации будет связь с Engine
        }
        return *s_Renderer;
    }

    void StaticRenderer::Clear(float r, float g, float b, float a)
    {
        GetRenderer().Clear(r, g, b, a);
    }

    void StaticRenderer::BeginScene(const Mat4& view, const Mat4& projection)
    {
        GetRenderer().BeginScene(view, projection);
    }

    void StaticRenderer::EndScene()
    {
        GetRenderer().EndScene();
    }

    void StaticRenderer::DrawQuad(const Rectangle2D& rect)
    {
        GetRenderer().DrawQuad(rect);
    }

    void StaticRenderer::DrawLine(const Line2D& line)
    {
        GetRenderer().DrawLine(line);
    }

    void StaticRenderer::DrawCircle(const Circle2D& circle)
    {
        GetRenderer().DrawCircle(circle);
    }

    void StaticRenderer::DrawTexture(
        uint32_t textureID,
        const Rectangle2D& rect,
        const Color* tint
    )
    {
        GetRenderer().DrawTexture(textureID, rect, tint);
    }

} // namespace Engine
