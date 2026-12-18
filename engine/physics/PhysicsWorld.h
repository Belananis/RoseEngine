// ============================================================================
// PhysicsWorld.h — Мир физики
// ============================================================================
// Глобальный менеджер физического мира.
// ============================================================================

#pragma once

#include "Core.h"
#include "math/Vec3.h"

namespace Engine {

    class ROSE_API PhysicsWorld
    {
    public:
        // Инициализация
        static void Initialize(float gravityY = -9.81f);

        // Шаг физики
        static void Step(float deltaTime);

        // Завершение
        static void Shutdown();

        // Получение гравитации
        static float GetGravity() { return s_GravityY; }
        static void SetGravity(float gravityY) { s_GravityY = gravityY; }

        // Статический рейкаст
        struct HitResult
        {
            bool Hit = false;
            Vec3 Position;
            Vec3 Normal;
            float Fraction = 1.0f;
        };

        static HitResult Raycast(const Vec3& origin, const Vec3& direction, float maxDistance = 1000.0f);

    private:
        static float s_GravityY;
    };

} // namespace Engine
