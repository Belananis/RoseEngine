// ============================================================================
// Log.h — Интерфейс системы логирования
// ============================================================================
// Многоуровневая система логирования с поддержкой:
//   - 5 уровней: Trace, Info, Warn, Error, Fatal
//   - Цветовой вывод в консоль (Windows + Unix)
//   - Форматирование через fmt library
//   - Поток-безопасность через mutex
// ============================================================================

#pragma once

#include "Core.h"
#include <fmt/format.h>
#include <string>
#include <fstream>
#include <mutex>
#include <chrono>
#include <sstream>

namespace Engine {

    // --- Уровни логирования ---
    enum class LogLevel
    {
        Trace  = 0,
        Info   = 1,
        Warn   = 2,
        Error  = 3,
        Fatal  = 4
    };

    // --- Цвета для консоли ---
    namespace LogColor
    {
        #ifdef ROSE_PLATFORM_WINDOWS
            // ANSI-коды цветов для Windows Console
            constexpr const char* Trace  = "\033[36m";  // Cyan
            constexpr const char* Info   = "\033[32m";  // Green
            constexpr const char* Warn   = "\033[33m";  // Yellow
            constexpr const char* Error  = "\033[31m";  // Red
            constexpr const char* Fatal  = "\033[35m";  // Magenta
            constexpr const char* Reset  = "\033[0m";   // Сброс
        #else
            constexpr const char* Trace  = "\033[36m";
            constexpr const char* Info   = "\033[32m";
            constexpr const char* Warn   = "\033[33m";
            constexpr const char* Error  = "\033[31m";
            constexpr const char* Fatal  = "\033[35m";
            constexpr const char* Reset  = "\033[0m";
        #endif
    }

    // --- Класс логгера ---
    class ROSE_API Log
    {
    public:
        Log();
        ~Log();

        // Инициализация системы логирования
        static void Initialize(
            LogLevel coreLevel = LogLevel::Info,
            LogLevel clientLevel = LogLevel::Info,
            const std::string& logFile = ""
        );

        // Завершение
        static void Shutdown();

        // Установка уровня логирования
        static void SetCoreLevel(LogLevel level);
        static void SetClientLevel(LogLevel level);

        // Получение текущего уровня
        static LogLevel GetCoreLevel();
        static LogLevel GetClientLevel();

        // Форматированное логирование
        template<typename... Args>
        static void CoreTrace(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Trace, "[Core]", format, args...);
        }

        template<typename... Args>
        static void CoreInfo(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Info, "[Core]", format, args...);
        }

        template<typename... Args>
        static void CoreWarn(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Warn, "[Core]", format, args...);
        }

        template<typename... Args>
        static void CoreError(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Error, "[Core]", format, args...);
        }

        template<typename... Args>
        static void CoreFatal(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Fatal, "[Core]", format, args...);
        }

        // Клиентские логи (для пользовательского кода)
        template<typename... Args>
        static void ClientTrace(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Trace, "[Client]", format, args...);
        }

        template<typename... Args>
        static void ClientInfo(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Info, "[Client]", format, args...);
        }

        template<typename... Args>
        static void ClientWarn(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Warn, "[Client]", format, args...);
        }

        template<typename... Args>
        static void ClientError(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Error, "[Client]", format, args...);
        }

        template<typename... Args>
        static void ClientFatal(const std::string& format, const Args&... args)
        {
            Log::LogMessage(LogLevel::Fatal, "[Client]", format, args...);
        }

        // Получить временную метку
        static std::string GetTimestamp();

    private:
        // Запись сообщения
        static void LogMessage(
            LogLevel level,
            const std::string& category,
            const std::string& format,
            const std::string& file,
            int line,
            const std::string& function
        );

        // Переопределение для макросов с файлом/строкой
        template<typename... Args>
        static void LogMessage(
            LogLevel level,
            const std::string& category,
            const std::string& format,
            const Args&... args
        )
        {
            std::string message = fmt::format(format, args...);
            LogMessage(level, category, message, "", 0, "");
        }

        // Вывод в консоль
        static void OutputToConsole(
            LogLevel level,
            const std::string& category,
            const std::string& message,
            const std::string& file,
            int line
        );

        // Запись в файл
        static void OutputToFile(
            LogLevel level,
            const std::string& category,
            const std::string& message
        );

        // Маппинг уровня в строку
        static std::string LevelToString(LogLevel level);

        // Маппинг уровня в цвет
        static const char* LevelToColor(LogLevel level);

        // --- Статические данные ---
        static LogLevel    s_CoreLevel;
        static LogLevel    s_ClientLevel;
        static std::ofstream s_LogFile;
        static std::mutex    s_Mutex;
        static bool          s_Initialized;
    };

} // namespace Engine

// ============================================================================
// Макросы для удобного логирования
// ============================================================================

// Core логи
#define CORE_TRACE(...)  ::Engine::Log::CoreTrace(__VA_ARGS__)
#define CORE_INFO(...)   ::Engine::Log::CoreInfo(__VA_ARGS__)
#define CORE_WARN(...)   ::Engine::Log::CoreWarn(__VA_ARGS__)
#define CORE_ERROR(...)  ::Engine::Log::CoreError(__FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)
#define CORE_FATAL(...)  ::Engine::Log::CoreFatal(__VA_ARGS__)

// Client логи
#define CLIENT_TRACE(...)  ::Engine::Log::ClientTrace(__VA_ARGS__)
#define CLIENT_INFO(...)   ::Engine::Log::ClientInfo(__VA_ARGS__)
#define CLIENT_WARN(...)   ::Engine::Log::ClientWarn(__VA_ARGS__)
#define CLIENT_ERROR(...)  ::Engine::Log::ClientError(__FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)
#define CLIENT_FATAL(...)  ::Engine::Log::ClientFatal(__VA_ARGS__)
