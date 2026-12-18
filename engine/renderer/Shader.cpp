// ============================================================================
// Shader.cpp — Реализация шейдера
// ============================================================================
// Загрузка GLSL из файлов, компиляция vertex/fragment шейдеров,
// связывание в программу, кэширование uniform-локаций.
// ============================================================================

#include "Shader.h"
#include "core/Log.h"
#include "platform/FileSystem.h"
#include <fstream>
#include <sstream>
#include <glad/gl.h>

namespace Engine {

    // ========================================================================
    // Конструкторы
    // ========================================================================

    Shader::Shader(const std::string& filePath)
        : m_FilePath(filePath)
    {
        CORE_INFO("Загрузка шейдера: {0}", filePath);
        LoadFromFile(filePath);
    }

    Shader::Shader(
        const std::string& vertexSrc,
        const std::string& fragmentSrc
    )
    {
        CORE_INFO("Создание шейдера из строк");
        LoadFromString(vertexSrc, fragmentSrc);
    }

    Shader::~Shader()
    {
        if (m_RenderID != 0)
        {
            glDeleteProgram(m_RenderID);
            m_RenderID = 0;
            CORE_INFO("Шейдер удалён: {0}", m_FilePath);
        }
    }

    // ========================================================================
    // Загрузка из файла
    // ========================================================================

    void Shader::LoadFromFile(const std::string& filePath)
    {
        std::string source = FileSystem::ReadFile(filePath);
        if (source.empty())
        {
            CORE_ERROR("Не удалось прочитать шейдер: {0}", filePath);
            return;
        }

        // Разделяем на vertex и fragment по маркеру
        size_t vertexPos = source.find("//VERTEX");
        size_t fragmentPos = source.find("//FRAGMENT");

        if (vertexPos == std::string::npos || fragmentPos == std::string::npos)
        {
            CORE_ERROR("Шейдер должен содержать //VERTEX и //FRAGMENT маркеры");
            return;
        }

        std::string vertexSrc = source.substr(0, vertexPos);
        std::string fragmentSrc = source.substr(fragmentPos + 12);

        LoadFromString(vertexSrc, fragmentSrc);
    }

    void Shader::LoadFromString(
        const std::string& vertexSrc,
        const std::string& fragmentSrc
    )
    {
        CreateProgram(
            CompileShader(GL_VERTEX_SHADER, vertexSrc),
            CompileShader(GL_FRAGMENT_SHADER, fragmentSrc)
        );
    }

    // ========================================================================
    // Компиляция
    // ========================================================================

    uint32_t Shader::CompileShader(unsigned int type, const std::string& source)
    {
        uint32_t id = glCreateShader(type);
        const char* src = source.c_str();
        glShaderSource(id, 1, &src, nullptr);
        glCompileShader(id);

        // Проверка ошибок компиляции
        int result;
        glGetShaderiv(id, GL_COMPILE_STATUS, &result);
        if (!result)
        {
            int len;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);
            char* message = new char[len];
            glGetShaderInfoLog(id, len, &len, message);

            const char* shaderType = (type == GL_VERTEX_SHADER) ? "vertex" : "fragment";
            CORE_ERROR("Ошибка компиляции {0} шейдера:", shaderType);
            CORE_ERROR("{0}", message);

            delete[] message;
            glDeleteShader(id);
            return 0;
        }

        return id;
    }

    void Shader::CreateProgram(
        uint32_t vertexShader,
        uint32_t fragmentShader
    )
    {
        m_RenderID = glCreateProgram();
        glAttachShader(m_RenderID, vertexShader);
        glAttachShader(m_RenderID, fragmentShader);
        glLinkProgram(m_RenderID);

        // Проверка ошибок линковки
        int result;
        glGetProgramiv(m_RenderID, GL_LINK_STATUS, &result);
        if (!result)
        {
            int len;
            glGetProgramiv(m_RenderID, GL_INFO_LOG_LENGTH, &len);
            char* message = new char[len];
            glGetProgramInfoLog(m_RenderID, len, &len, message);
            CORE_ERROR("Ошибка линковки шейдерной программы:");
            CORE_ERROR("{0}", message);
            delete[] message;
            glDeleteProgram(m_RenderID);
            m_RenderID = 0;
            return;
        }

        // Удаляем шейдеры — они больше не нужны
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        CORE_INFO("Шейдерная программа создана: {0}", m_RenderID);
    }

    void Shader::Compile()
    {
        // Уже скомпилирован в конструкторе
    }

    // ========================================================================
    // Bind / Unbind
    // ========================================================================

    void Shader::Bind() const
    {
        glUseProgram(m_RenderID);
    }

    void Shader::Unbind() const
    {
        glUseProgram(0);
    }

    // ========================================================================
    // Uniforms
    // ========================================================================

    int Shader::GetUniformLocation(const std::string& name) const
    {
        return GetCachedUniformLocation(name);
    }

    int Shader::GetCachedUniformLocation(const std::string& name) const
    {
        // Проверяем кэш
        auto it = m_UniformLocationCache.find(name);
        if (it != m_UniformLocationCache.end())
        {
            return it->second;
        }

        // Запрашиваем у OpenGL
        int location = glGetUniformLocation(m_RenderID, name.c_str());
        if (location == -1)
        {
            CORE_WARN("Uniform '{0}' не найден в шейдере", name);
        }

        // Кэшируем
        m_UniformLocationCache[name] = location;
        return location;
    }

    void Shader::SetUniformFloat(const std::string& name, float value) const
    {
        int loc = GetCachedUniformLocation(name);
        if (loc != -1)
            glUniform1f(loc, value);
    }

    void Shader::SetUniformVec2(const std::string& name, const Vec2& value) const
    {
        int loc = GetCachedUniformLocation(name);
        if (loc != -1)
            glUniform2f(loc, value.x, value.y);
    }

    void Shader::SetUniformVec3(const std::string& name, const Vec3& value) const
    {
        int loc = GetCachedUniformLocation(name);
        if (loc != -1)
            glUniform3f(loc, value.x, value.y, value.z);
    }

    void Shader::SetUniformVec4(const std::string& name, const Vec4& value) const
    {
        int loc = GetCachedUniformLocation(name);
        if (loc != -1)
            glUniform4f(loc, value.x, value.y, value.z, value.w);
    }

    void Shader::SetUniformMat4(const std::string& name, const Mat4& value) const
    {
        int loc = GetCachedUniformLocation(name);
        if (loc != -1)
            glUniformMatrix4fv(loc, 1, GL_FALSE, value.Data());
    }

    void Shader::SetUniformIntArray(const std::string& name, const int* values, int count) const
    {
        int loc = GetCachedUniformLocation(name);
        if (loc != -1)
            glUniform1iv(loc, count, values);
    }

    void Shader::SetUniformFloatArray(const std::string& name, const float* values, int count) const
    {
        int loc = GetCachedUniformLocation(name);
        if (loc != -1)
            glUniform1fv(loc, count, values);
    }

    // ========================================================================
    // Фабрика
    // ========================================================================

    std::unique_ptr<Shader> Shader::Create(const std::string& filePath)
    {
        return std::make_unique<Shader>(filePath);
    }

    std::unique_ptr<Shader> Shader::Create(
        const std::string& vertexSrc,
        const std::string& fragmentSrc
    )
    {
        return std::make_unique<Shader>(vertexSrc, fragmentSrc);
    }

} // namespace Engine
