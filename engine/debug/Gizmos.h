// ============================================================================
// Gizmos.h — Gizmos для редактора
// ============================================================================
// Интерактивные примитивы для редактора сцен:
//   - Оси координат
//   - Боксы выбора
//   - Сетки перемещения
// ============================================================================

#pragma once

#include "Core.h"
#include "math/Vec3.h"
#include "math/Mat4.h"
#include "math/Color.h"
#include <vector>

namespace Engine {

    class Renderer;

    struct ROSE_API GizmoLine
    {
        Vec3 Start;
        Vec3 End;
        Color Color;
        Mat4 Transform; // дополнительная трансформация

        GizmoLine() : Color(Color::White()) {}
        GizmoLine(const Vec3& s, const Vec3& e, const Color& c = Color::White())
            : Start(s), End(e), Color(c) {}
    };

    class ROSE_API Gizmos
    {
    public:
        // Очистка
        static void Clear();

        // Установка матрицы трансформации для всех последующих gizmos
        static void SetTransform(const Mat4& transform);

        // Рисование линии
        static void AddLine(const Vec3& start, const Vec3& end,
                            const Color& color = Color::White());

        // Рисование квадрата (2D)
        static void AddRectangle2D(const Vec2& position, const Vec2& size,
                                   const Color& color = Color::White());

        // Рисование круга (2D)
        static void AddCircle2D(const Vec2& position, float radius,
                                const Color& color = Color::White(),
                                int segments = 32);

        // Рисование 3D-бокса
        static void AddBox(const Vec3& position, const Vec3& size,
                           const Color& color = Color::White());

        // Рисование сферы
        static void AddSphere(const Vec3& position, float radius,
                              const Color& color = Color::White(),
                              int segments = 16);

        // Рисование оси
        static void AddAxis(const Vec3& position, float length = 1.0f);

        // Отрисовка
        static void Render(Renderer& renderer);

        // Получение количества
        static size_t GetLineCount() { return s_Lines.size(); }

    private:
        static std::vector<GizmoLine> s_Lines;
        static Mat4 s_CurrentTransform;
    };

} // namespace Engine
