// ============================================================================
// Platform.h — Абстракция платформозависимых функций
// ============================================================================
// Определяет интерфейс для платформозависимых операций:
//   - Инициализация OpenGL (GLAD)
//   - Файловая система
//   - Время
//   - Прерывания
// ============================================================================

#pragma once

#include "Core.h"

namespace Engine::Platform {

    // --- OpenGL ---
    namespace OpenGL
    {
        // Инициализация GLAD (загрузка OpenGL функций)
        ROSE_API bool Init();

        // Получение информации о GPU
        ROSE_API std::string GetVendor();
        ROSE_API std::string GetRenderer();
        ROSE_API std::string GetVersion();
    }

    // --- Файловая система ---
    namespace FileSystem
    {
        // Проверка существования файла
        ROSE_API bool FileExists(const std::string& path);

        // Проверка существования директории
        ROSE_API bool DirectoryExists(const std::string& path);

        // Создание директории
        ROSE_API bool CreateDirectory(const std::string& path);

        // Чтение всего файла в строку
        ROSE_API std::string ReadFile(const std::string& path);

        // Запись строки в файл
        ROSE_API bool WriteFile(const std::string& path, const std::string& data);

        // Получение расширения файла
        ROSE_API std::string GetFileExtension(const std::string& path);

        // Получение имени файла без расширения
        ROSE_API std::string GetFileName(const std::string& path);

        // Получение корневой директории приложения
        ROSE_API std::string GetAppDirectory();

        // Получение директории ресурсов
        ROSE_API std::string GetAssetsDirectory();

        // Получение директории сохранений
        ROSE_API std::string GetSaveDirectory();
    }

    // --- Время ---
    namespace Time
    {
        // Текущее время в секундах (высокое разрешение)
        ROSE_API double GetTime();

        // Миллисекунды с начала работы
        ROSE_API uint64_t GetTickCount();

        // Задержка (sleep)
        ROSE_API void Sleep(uint32_t milliseconds);
    }

    // --- Прерывания ---
    namespace Debug
    {
        // Breakpoint
        ROSE_API void Breakpoint();

        // Проверка наличия отладчика
        ROSE_API bool IsDebuggerPresent();
    }

} // namespace Engine::Platform
