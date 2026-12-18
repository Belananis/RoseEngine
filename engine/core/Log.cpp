// ============================================================================
// Log.cpp — Реализация системы логирования
// ============================================================================
// Реализует многоуровневое логирование с выводом в консоль и файл.
// Использует fmt library для форматирования строк.
// Потокобезопасна через std::mutex.
// ============================================================================

#include "Log.h"
#include <iostream>
#include <iomanip>

namespace Engine {

    // --- Инициализация статических данных ---
    LogLevel    Log::s_CoreLevel    = LogLevel::Info;
    LogLevel    Log::s_ClientLevel  = LogLevel::Info;
    std::ofstream Log::s_LogFile;
    std::mutex    Log::s_Mutex;
    bool          Log::s_Initialized = false;

    // ========================================================================
    // Конструктор / Деструктор
    // ========================================================================

    Log::Log()
    {
        if (!s_Initialized)
        {
            Initialize();
        }
    }

    Log::~Log()
    {
        Shutdown();
    }

    // ========================================================================
    // Инициализация / Завершение
    // ========================================================================

    void Log::Initialize(
        LogLevel coreLevel,
        LogLevel clientLevel,
        const std::string& logFile
    )
    {
        s_CoreLevel    = coreLevel;
        s_ClientLevel  = clientLevel;
        s_Initialized  = true;

        // Открытие файла логирования
        if (!logFile.empty())
        {
            s_LogFile.open(logFile, std::ios::out | std::ios::app);
            if (s_LogFile.is_open())
            {
                CORE_INFO("Файл логирования: {0}", logFile);
            }
            else
            {
                CORE_WARN("Не удалось открыть файл логирования: {0}", logFile);
            }
        }

        CORE_INFO("Система логирования инициализирована");
        CORE_INFO("  Core Level:   {0}", LevelToString(s_CoreLevel));
        CORE_INFO("  Client Level: {0}", LevelToString(s_ClientLevel));
    }

    void Log::Shutdown()
    {
        if (s_LogFile.is_open())
        {
            s_LogFile.close();
        }
        s_Initialized = false;
        CORE_INFO("Система логирования завершена");
    }

    // ========================================================================
    // Установка уровней
    // ========================================================================

    void Log::SetCoreLevel(LogLevel level)
    {
        std::lock_guard<std::mutex> lock(s_Mutex);
        s_CoreLevel = level;
        CORE_INFO("Core Level изменён на: {0}", LevelToString(level));
    }

    void Log::SetClientLevel(LogLevel level)
    {
        std::lock_guard<std::mutex> lock(s_Mutex);
        s_ClientLevel = level;
        CORE_INFO("Client Level изменён на: {0}", LevelToString(level));
    }

    LogLevel Log::GetCoreLevel()
    {
        return s_CoreLevel;
    }

    LogLevel Log::GetClientLevel()
    {
        return s_ClientLevel;
    }

    // ========================================================================
    // Запись сообщения
    // ========================================================================

    void Log::LogMessage(
        LogLevel level,
        const std::string& category,
        const std::string& message,
        const std::string& file,
        int line,
        const std::string& function
    )
    {
        std::lock_guard<std::mutex> lock(s_Mutex);

        // Определяем, какой уровень проверять
        LogLevel checkLevel = (category == "[Core]") ? s_CoreLevel : s_ClientLevel;

        // Пропускаем сообщения ниже текущего уровня
        if (level < checkLevel)
            return;

        // Формируем заголовок
        std::string timestamp = GetTimestamp();
        std::string levelStr = LevelToString(level);
        const char* color = LevelToColor(level);

        // Формируем полный текст сообщения
        std::ostringstream oss;
        oss << color << "[" << timestamp << "] "
            << "[" << levelStr << "] "
            << "[" << category << "] ";

        if (!file.empty())
        {
            // Извлекаем только имя файла без пути
            size_t pos = file.find_last_of("/\\");
            std::string fileName = (pos != std::string::npos)
                ? file.substr(pos + 1)
                : file;
            oss << fileName << ":" << line << " ";
            if (!function.empty())
                oss << function << "() ";
        }

        oss << message << LogColor::Reset << std::endl;

        std::string fullMessage = oss.str();

        // Вывод в консоль
        std::cout << fullMessage;

        // Запись в файл
        OutputToFile(level, category, fullMessage);

        // Остановка при фатальной ошибке
        if (level == LogLevel::Fatal)
        {
            std::cerr << "FATAL ERROR: " << message << std::endl;
            std::abort();
        }
    }

    // ========================================================================
    // Вспомогательные функции
    // ========================================================================

    std::string Log::GetTimestamp()
    {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()
        ) % 1000;

        std::ostringstream oss;
        struct tm tm_buf;
        #ifdef ROSE_PLATFORM_WINDOWS
            localtime_s(&tm_buf, &time_t);
        #else
            localtime_r(&time_t, &tm_buf);
        #endif
        oss << std::put_time(&tm_buf, "%H:%M:%S");
        oss << "." << std::setfill('0') << std::setw(3) << ms.count();
        return oss.str();
    }

    std::string Log::LevelToString(LogLevel level)
    {
        switch (level)
        {
            case LogLevel::Trace:  return "TRACE";
            case LogLevel::Info:   return "INFO";
            case LogLevel::Warn:   return "WARN";
            case LogLevel::Error:  return "ERROR";
            case LogLevel::Fatal:  return "FATAL";
            default:               return "UNKNOWN";
        }
    }

    const char* Log::LevelToColor(LogLevel level)
    {
        switch (level)
        {
            case LogLevel::Trace:  return LogColor::Trace;
            case LogLevel::Info:   return LogColor::Info;
            case LogLevel::Warn:   return LogColor::Warn;
            case LogLevel::Error:  return LogColor::Error;
            case LogLevel::Fatal:  return LogColor::Fatal;
            default:               return LogColor::Reset;
        }
    }

    void Log::OutputToConsole(
        LogLevel /*level*/,
        const std::string& /*category*/,
        const std::string& /*message*/,
        const std::string& /*file*/,
        int /*line*/
    )
    {
        // Уже выведено в LogMessage
    }

    void Log::OutputToFile(
        LogLevel level,
        const std::string& /*category*/,
        const std::string& message
    )
    {
        if (s_LogFile.is_open())
        {
            // Убираем ANSI-коды цветов для файла
            std::string cleanMessage = message;
            size_t pos = 0;
            while ((pos = cleanMessage.find("\033[")) != std::string::npos)
            {
                size_t end = cleanMessage.find('m', pos);
                if (end != std::string::npos)
                    cleanMessage.erase(pos, end - pos + 1);
                else
                    break;
            }
            s_LogFile << cleanMessage;
            s_LogFile.flush();
        }
    }

} // namespace Engine
