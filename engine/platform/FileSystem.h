// ============================================================================
// FileSystem.h — Абстракция файловой системы
// ============================================================================
// Кроссплатформенная работа с файлами и директориями.
// ============================================================================

#pragma once

#include "Platform.h"
#include <fstream>
#include <sstream>
#include <filesystem>

namespace Engine::Platform::FileSystem {

    // ========================================================================
    // Файловые операции
    // ========================================================================

    inline bool FileExists(const std::string& path)
    {
        return std::filesystem::exists(path);
    }

    inline bool DirectoryExists(const std::string& path)
    {
        return std::filesystem::exists(path) &&
               std::filesystem::is_directory(path);
    }

    inline bool CreateDirectory(const std::string& path)
    {
        return std::filesystem::create_directories(path);
    }

    inline std::string ReadFile(const std::string& path)
    {
        std::ifstream file(path, std::ios::in | std::ios::binary);
        if (!file.is_open())
        {
            CORE_WARN("Файл не открыт: {0}", path);
            return "";
        }

        std::stringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

    inline bool WriteFile(const std::string& path, const std::string& data)
    {
        std::ofstream file(path, std::ios::out | std::ios::binary);
        if (!file.is_open())
        {
            CORE_ERROR("Файл не создан: {0}", path);
            return false;
        }

        file.write(data.c_str(), data.size());
        file.close();
        return true;
    }

    inline std::string GetFileExtension(const std::string& path)
    {
        std::filesystem::path p(path);
        return p.extension().string();
    }

    inline std::string GetFileName(const std::string& path)
    {
        std::filesystem::path p(path);
        return p.filename().string();
    }

    // ========================================================================
    // Директории
    // ========================================================================

    inline std::string GetAppDirectory()
    {
        // Текущая рабочая директория
        return std::filesystem::current_path().string();
    }

    inline std::string GetAssetsDirectory()
    {
        return GetAppDirectory() + "/assets";
    }

    inline std::string GetSaveDirectory()
    {
        #ifdef ROSE_PLATFORM_WINDOWS
            // Windows: AppData/RoseEngine/SaveData
            const char* appData = std::getenv("APPDATA");
            if (appData)
                return std::string(appData) + "/RoseEngine/SaveData";
        #elif defined(ROSE_PLATFORM_LINUX)
            // Linux: ~/.config/RoseEngine/
            const char* home = std::getenv("HOME");
            if (home)
                return std::string(home) + "/.config/RoseEngine";
        #endif

        return GetAppDirectory() + "/saves";
    }

} // namespace Engine::Platform::FileSystem
