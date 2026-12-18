// ============================================================================
// DebugDraw.h — Визуализация отладочных примитивов
// ============================================================================
// Рисование линий, сфер, AABB, точек для отладки физики и коллизий.
// ============================================================================

#pragma once

#include "Core.h"
#include "math/Vec3.h"
#include "math/Vec2.h"
#include "math/Color.h"
#include <vector>

namespace Engine {

    class Renderer;

    struct ROSE_API DebugLine
    {
        Vec3 Start;
        Vec3 End;
        Color Color;

        DebugLine(const Vec3& s, const Vec3& e, const Color& c = Color::White())
            : Start(s), End(e), Color(c) {}
    };

    struct ROSE_API DebugSphere
    {
        Vec3 Center;
        float Radius;
        Color Color;
        int Segments = 16;

        DebugSphere(const Vec3& c, float r, const Color& col = Color::White())
            : Center(c), Radius(r), Color(col) {}
    };

    struct ROSE_API DebugBox
    {
        Vec3 Center;
        Vec3 HalfSize;
        Color Color;

        DebugBox(const Vec3& c, const Vec3& hs, const Color& col = Color::White())
            : Center(c), HalfSize(hs), Color(col) {}
    };

    class ROSE_API DebugDraw
    {
    public:
        // Очистка отладочных примитивов
        static void Clear();

        // Рисование линии
        static void DrawLine(const Vec3& start, const Vec3& end,
                             const Color& color = Color::White());

        // Рисование 2D-линии
        static void DrawLine2D(const Vec2& start, const Vec2& end,
                               const Color& color = Color::White());

        // Рисование точки
        static void DrawPoint(const Vec3& position, float size = 5.0f,
                              const Color& color = Color::Red());

        // Рисование сферы
        static void DrawSphere(const Vec3& center, float radius,
                               const Color& color = Color::Cyan());

        // Рисование AABB
        static void DrawBox(const Vec3& center, const Vec3& halfSize,
                            const Color& color = Color::Yellow());

        // Рисование оси (X=красный, Y=зелёный, Z=синий)
        static void DrawAxis(const Vec3& position, float size = 1.0f);

        // Рисование сетки
        static void DrawGrid(const Vec3& center, float size = 10.0f,
                             int divisions = 10);

        // Отрисовка всех примитивов через рендерер
        static void Render(Renderer& renderer);

        // Получение количества примитивов
        static size_t GetLineCount() { return s_Lines.size(); }
        static size_t GetSphereCount() { return s_Spheres.size(); }
        static size_t GetBoxCount() { return s_Boxes.size(); }

    private:
        static std::vector<DebugLine>    s_Lines;
        static std::vector<DebugSphere>  s_Spheres;
        static std::vector<DebugBox>     s_Boxes;
    };

} // namespace Engine
