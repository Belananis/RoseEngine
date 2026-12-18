// ============================================================================
// Profiler.cpp — Реализация профайлера
// ============================================================================

#include "Profiler.h"
#include "core/Log.h"

namespace Engine {

    // ========================================================================
    // ProfilerScope
    // ========================================================================

    Profiler::ProfilerScope::ProfilerScope(const std::string& name)
        : m_Name(name)
    {
        // Проверяем, включён ли профайлер (через глобальный указатель)
        m_Enabled = true;
        if (m_Enabled)
        {
            // TODO: получить глобальный Profiler и начать секцию
        }
    }

    Profiler::ProfilerScope::~ProfilerScope()
    {
        if (m_Enabled)
        {
            // TODO: получить глобальный Profiler и завершить секцию
        }
    }

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    Profiler::Profiler()
        : m_Enabled(true)
    {
        CORE_INFO("Profiler инициализирован");
    }

    Profiler::~Profiler()
    {
        CORE_INFO("Profiler завершён. Всего сэмплов: {0}", m_Samples.size());
    }

    // ========================================================================
    // Измерение
    // ========================================================================

    void Profiler::BeginScope(const std::string& name)
    {
        if (!m_Enabled)
            return;

        m_ScopeStack.push({name, 0.0});
    }

    void Profiler::EndScope(const std::string& name)
    {
        if (!m_Enabled || m_ScopeStack.empty())
            return;

        auto& scope = m_ScopeStack.top();
        double duration = /* вычислить */ 0.0;

        m_Samples.push_back({scope.Name, scope.StartTime, duration, m_CurrentFrame});
        m_ScopeStack.pop();
    }

    void Profiler::BeginFrame()
    {
        m_FrameStart = std::chrono::high_resolution_clock::now();
        m_CurrentFrame++;
        m_Samples.clear();
    }

    void Profiler::EndFrame()
    {
        auto end = std::chrono::high_resolution_clock::now();
        double frameTime = std::chrono::duration<double, std::milli>(
            end - m_FrameStart
        ).count();
        m_FrameTimes.push_back(frameTime);

        // Ограничиваем историю
        if (m_FrameTimes.size() > 1000)
            m_FrameTimes.erase(m_FrameTimes.begin());
    }

    // ========================================================================
    // Статистика
    // ========================================================================

    double Profiler::GetAverageFrameTime() const
    {
        if (m_FrameTimes.empty())
            return 0.0;

        double sum = 0.0;
        for (double t : m_FrameTimes)
            sum += t;

        return sum / m_FrameTimes.size();
    }

    double Profiler::GetTime(const std::string& name) const
    {
        double total = 0.0;
        int count = 0;

        for (const auto& sample : m_Samples)
        {
            if (sample.Name == name)
            {
                total += sample.Duration;
                count++;
            }
        }

        return count > 0 ? total / count : 0.0;
    }

    void Profiler::Clear()
    {
        m_Samples.clear();
        m_FrameTimes.clear();
    }

} // namespace Engine
