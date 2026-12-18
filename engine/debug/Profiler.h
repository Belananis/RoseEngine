// ============================================================================
// Profiler.h — Профайлер производительности
// ============================================================================
// Измерение времени выполнения участков кода.
// ============================================================================

#pragma once

#include "Core.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <chrono>

namespace Engine {

    struct ROSE_API ProfilerSample
    {
        std::string Name;
        double StartTime;   // мс
        double Duration;    // мс
        uint32_t Frame;
    };

    class ROSE_API Profiler
    {
    public:
        Profiler();
        ~Profiler();

        // Начало измерения
        void BeginScope(const std::string& name);

        // Конец измерения
        void EndScope(const std::string& name);

        // Измерение всего кадра
        void BeginFrame();
        void EndFrame();

        // Получение результатов
        std::vector<ProfilerSample> GetSamples() const { return m_Samples; }

        // Получение среднего времени фрейма (мс)
        double GetAverageFrameTime() const;

        // Получение времени по имени
        double GetTime(const std::string& name) const;

        // Очистка
        void Clear();

        // Включение/выключение
        void Enable() { m_Enabled = true; }
        void Disable() { m_Enabled = false; }
        bool IsEnabled() const { return m_Enabled; }

        // Макрос для удобного использования
        // PROFILE_SCOPE("MyFunction")
        #define PROFILE_SCOPE(name) \
            ::Engine::ProfilerScope __profileScope##__LINE__(name)

        class ROSE_API ProfilerScope
        {
        public:
            ProfilerScope(const std::string& name);
            ~ProfilerScope();

        private:
            std::string m_Name;
            bool m_Enabled;
        };
    };

} // namespace Engine

// Макрос для профилирования
#define PROFILE_FUNCTION() ENGINE::ProfilerScope __profileScope##__LINE__(__FUNCTION__)
