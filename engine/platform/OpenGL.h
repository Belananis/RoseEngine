// ============================================================================
// OpenGL.h — Загрузка OpenGL (GLAD)
// ============================================================================
// Инициализация GLAD — загрузка указателей на OpenGL функции.
// ============================================================================

#pragma once

#include "Platform.h"

namespace Engine::Platform::OpenGL {

    // ========================================================================
    // Инициализация
    // ========================================================================

    inline bool Init()
    {
        // GLAD загружает функции OpenGL через GLFW
        // gladLoadGLLoader должен вызываться с GLFW-провайдером

        #ifdef ROSE_PLATFORM_WINDOWS
            // Windows: используем GLFW-провайдер
            gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        #elif defined(ROSE_PLATFORM_LINUX)
            // Linux: аналогично
            gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        #endif

        // Проверка успешной загрузки
        if (!gladLoadGLLoader(nullptr))
        {
            CORE_ERROR("Не удалось инициализировать GLAD!");
            return false;
        }

        CORE_INFO("OpenGL версия: {0}", (const char*)glGetString(GL_VERSION));
        CORE_INFO("GPU вендор: {0}", (const char*)glGetString(GL_VENDOR));
        CORE_INFO("GPU рендерер: {0}", (const char*)glGetString(GL_RENDERER));

        return true;
    }

    inline std::string GetVendor()
    {
        return std::string(reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
    }

    inline std::string GetRenderer()
    {
        return std::string(reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    }

    inline std::string GetVersion()
    {
        return std::string(reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    }

} // namespace Engine::Platform::OpenGL
