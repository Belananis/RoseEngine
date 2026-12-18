// ============================================================================
// Shader.h — Класс шейдера (GLSL)
// ============================================================================
// Загрузка, компиляция и использование GLSL шейдеров.
// Поддержка vertex и fragment шейдеров, uniform-переменных.
// ============================================================================

#pragma once

#include "Core.h"
#include <string>
#include <unordered_map>

namespace Engine {

    class ROSE_API Shader
    {
    public:
        Shader(const std::string& filePath);
        Shader(
            const std::string& vertexSrc,
            const std::string& fragmentSrc
        );
        ~Shader();

        // Загрузка шейдера из файла
        void LoadFromFile(const std::string& filePath);

        // Загрузка из строк
        void LoadFromString(
            const std::string& vertexSrc,
            const std::string& fragmentSrc
        );

        // Компиляция и связывание
        void Compile();

        // Активация шейдера
        void Bind() const;

        // Деактивация
        void Unbind() const;

        // Uniform-переменные
        void SetUniformFloat(const std::string& name, float value) const;
        void SetUniformVec2(const std::string& name, const Vec2& value) const;
        void SetUniformVec3(const std::string& name, const Vec3& value) const;
        void SetUniformVec4(const std::string& name, const Vec4& value) const;
        void SetUniformMat4(const std::string& name, const Mat4& value) const;
        void SetUniformIntArray(const std::string& name, const int* values, int count) const;
        void SetUniformFloatArray(const std::string& name, const float* values, int count) const;

        // Получение ID uniform-переменной
        int GetUniformLocation(const std::string& name) const;

        // Получение пути к файлу
        const std::string& GetFilePath() const { return m_FilePath; }

        // Получение OpenGL ID
        uint32_t GetID() const { return m_RenderID; }

        // Фабричная функция
        static std::unique_ptr<Shader> Create(const std::string& filePath);
        static std::unique_ptr<Shader> Create(
            const std::string& vertexSrc,
            const std::string& fragmentSrc
        );

    private:
        // Чтение файла
        std::string ReadFile(const std::string& filePath);

        // Компиляция одного шейдера
        uint32_t CompileShader(unsigned int type, const std::string& source);

        // Создание программы
        void CreateProgram(
            uint32_t vertexShader,
            uint32_t fragmentShader
        );

        // Получение uniform с кэшированием
        int GetCachedUniformLocation(const std::string& name) const;

        // Данные
        std::string  m_FilePath;
        uint32_t     m_RenderID = 0;

        // Кэш uniform-локаций
        mutable std::unordered_map<std::string, int> m_UniformLocationCache;
    };

} // namespace Engine
