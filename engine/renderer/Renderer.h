// ============================================================================
// Renderer.h — Интерфейс рендерера
// ============================================================================
// Абстрактный интерфейс графического рендерера.
// Определяет базовые операции: очистка, отрисовка примитивов, работа
// с шейдерами, текстурами и кадрами.
// ============================================================================

#pragma once

#include "Core.h"
#include "math/Vec3.h"
#include "math/Color.h"
#include "math/Mat4.h"

namespace Engine {

    // --- Перечисление примитивов для отрисовки ---
    enum class PrimitiveType
    {
        TriangleStrip,
        TriangleFan,
        TriangleList,
        LineStrip,
        LineList,
        PointList
    };

    // --- Структура 2D-фигуры ---
    struct ROSE_API Rectangle2D
    {
        Vec2 position;
        Vec2 size;
        Color color;
        float rotation = 0.0f; // в радианах

        Rectangle2D() : position(0, 0), size(1, 1), color(Color::White()) {}
        Rectangle2D(const Vec2& pos, const Vec2& sz, const Color& col = Color::White())
            : position(pos), size(sz), color(col) {}
    };

    // --- Структура 2D-линии ---
    struct ROSE_API Line2D
    {
        Vec2 start;
        Vec2 end;
        Color color;

        Line2D() : color(Color::White()) {}
        Line2D(const Vec2& s, const Vec2& e, const Color& col = Color::White())
            : start(s), end(e), color(col) {}
    };

    // --- Структура 2D-круга ---
    struct ROSE_API Circle2D
    {
        Vec2 position;
        float radius;
        Color color;
        int segments = 32;

        Circle2D() : radius(1.0f), color(Color::White()), segments(32) {}
        Circle2D(const Vec2& pos, float r, const Color& col = Color::White())
            : position(pos), radius(r), color(col) {}
    };

    // --- Интерфейс рендерера ---
    class ROSE_API Renderer
    {
    public:
        virtual ~Renderer() = default;

        // Инициализация рендерера
        virtual void Initialize() = 0;

        // Очистка экрана
        virtual void Clear(
            float r = 0.0f, float g = 0.0f,
            float b = 0.0f, float a = 1.0f
        ) = 0;

        // Запуск кадра
        virtual void BeginScene(
            const Mat4& viewMatrix,
            const Mat4& projectionMatrix
        ) = 0;

        // Завершение кадра
        virtual void EndScene() = 0;

        // Отрисовка 2D-фигуры
        virtual void DrawQuad(
            const Rectangle2D& rect
        ) = 0;

        // Отрисовка 2D-линии
        virtual void DrawLine(const Line2D& line) = 0;

        // Отрисовка 2D-круга
        virtual void DrawCircle(const Circle2D& circle) = 0;

        // Отрисовка текстуры (спрайт)
        virtual void DrawTexture(
            uint32_t textureID,
            const Rectangle2D& rect,
            const Color* tint = nullptr
        ) = 0;

        // Отрисовка сырых вершин
        virtual void DrawVertices(
            const void* vertices,
            uint32_t vertexCount,
            uint32_t stride,
            const void* indices = nullptr,
            uint32_t indexCount = 0
        ) = 0;

        // Установка активного шейдера
        virtual void SetShader(void* shader) = 0;

        // Отправка uniform-переменной (float)
        virtual void SetUniformFloat(const std::string& name, float value) = 0;
        virtual void SetUniformVec2(const std::string& name, const Vec2& value) = 0;
        virtual void SetUniformVec3(const std::string& name, const Vec3& value) = 0;
        virtual void SetUniformVec4(const std::string& name, const Color& value) = 0;
        virtual void SetUniformMat4(const std::string& name, const Mat4& value) = 0;
        virtual void SetUniformIntArray(const std::string& name, const int* values, int count) = 0;

        // Получение ширины/высоты окна
        virtual uint32_t GetWidth()  const = 0;
        virtual uint32_t GetHeight() const = 0;
    };

    // --- Статический рендерер (single-command-buffer) ---
    class ROSE_API StaticRenderer
    {
    public:
        // Получить рендерер из окна
        static Renderer& GetRenderer();

        // Очистка
        static void Clear(
            float r = 0.0f, float g = 0.0f,
            float b = 0.0f, float a = 1.0f
        );

        // Начало/конец сцены
        static void BeginScene(const Mat4& view, const Mat4& projection);
        static void EndScene();

        // Отрисовка
        static void DrawQuad(const Rectangle2D& rect);
        static void DrawLine(const Line2D& line);
        static void DrawCircle(const Circle2D& circle);
        static void DrawTexture(
            uint32_t textureID,
            const Rectangle2D& rect,
            const Color* tint = nullptr
        );
    };

} // namespace Engine
