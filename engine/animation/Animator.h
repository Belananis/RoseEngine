// ============================================================================
// Animator.h — Компонент-контроллер анимации
// ============================================================================
// Управляет анимациями сущности.
// Поддержка: play, pause, stop, blend, state machine.
// ============================================================================

#pragma once

#include "Core.h"
#include "math/Vec3.h"
#include <string>
#include <unordered_map>
#include <vector>

namespace Engine {

    // --- Состояние анимации ---
    struct ROSE_API AnimationState
    {
        std::string Name;
        float Time = 0.0f;
        float Speed = 1.0f;
        bool Looping = true;
        bool Playing = false;
        bool Finished = false;

        //_blend
        float BlendWeight = 1.0f;
    };

    // --- Ключевой кадр анимации ---
    struct ROSE_API AnimationKeyframe
    {
        float Time;       // время в секундах
        Vec3  Position;   // позиция
        Vec3  Rotation;   // вращение (Euler)
        Vec3  Scale;      // масштаб
    };

    // --- Клип анимации ---
    class ROSE_API AnimationClip
    {
    public:
        AnimationClip(const std::string& name, float duration);

        const std::string& GetName() const { return m_Name; }
        float GetDuration() const { return m_Duration; }

        void AddKeyframe(const AnimationKeyframe& keyframe);
        const std::vector<AnimationKeyframe>& GetKeyframes() const { return m_Keyframes; }

        // Интерполяция позиции/вращения/масштаба на заданном времени
        Vec3 InterpolatePosition(float time) const;
        Vec3 InterpolateRotation(float time) const;
        Vec3 InterpolateScale(float time) const;

    private:
        std::string  m_Name;
        float        m_Duration;
        std::vector<AnimationKeyframe> m_Keyframes;
    };

    // --- Аниматор (компонент) ---
    class ROSE_API Animator
    {
    public:
        Animator();
        ~Animator();

        // Добавление клипа
        void AddClip(const std::unique_ptr<AnimationClip>& clip);

        // Воспроизведение
        void Play(const std::string& clipName);
        void Pause();
        void Resume();
        void Stop();

        // Переключение состояния
        void SetState(const std::string& stateName);
        const std::string& GetCurrentState() const { return m_CurrentState; }

        // Обновление
        void Update(float deltaTime);

        // Свойства
        float GetTime() const { return m_CurrentTime; }
        float GetSpeed() const { return m_Speed; }
        void SetSpeed(float speed) { m_Speed = speed; }
        bool IsPlaying() const { return m_Playing; }
        bool IsLooping() const { return m_Looping; }
        void SetLooping(bool looping) { m_Looping = looping; }

        // Получение трансформации из текущей анимации
        Vec3 GetCurrentPosition() const;
        Vec3 GetCurrentRotation() const;
        Vec3 GetCurrentScale() const;

    private:
        // Поиск клипа
        AnimationClip* FindClip(const std::string& name);

        // Данные
        std::unordered_map<std::string, std::unique_ptr<AnimationClip>> m_Clips;
        std::string m_CurrentState;
        std::string m_CurrentClip;

        float m_CurrentTime = 0.0f;
        float m_Speed = 1.0f;
        bool  m_Playing = false;
        bool  m_Looping = true;
    };

} // namespace Engine
