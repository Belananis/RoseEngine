// ============================================================================
// Texture.h — Класс текстуры (OpenGL + STB)
// ============================================================================
// Загрузка изображений через STB image, создание OpenGL текстур.
// Поддержка: RGBA, RGB, grayscale, mipmaps.
// ============================================================================

#pragma once

#include "Core.h"

namespace Engine {

    // --- Форматы текстур ---
    enum class TextureFormat
    {
        None = 0,
        RGBA,
        RGB,
        RG,
        R,
        Depth
    };

    // --- Класс текстуры ---
    class ROSE_API Texture
    {
    public:
        Texture();
        Texture(const std::string& filePath);
        Texture(uint32_t width, uint32_t height, TextureFormat format = TextureFormat::RGBA);
        ~Texture();

        // Загрузка из файла
        void LoadFromFile(const std::string& filePath);

        // Создание из данных в памяти
        void LoadFromMemory(
            const void* data,
            uint32_t size,
            uint32_t width,
            uint32_t height,
            TextureFormat format = TextureFormat::RGBA
        );

        // Операции
        void Bind(uint32_t slot = 0) const;
        void Unbind() const;

        // Свойства
        uint32_t GetWidth()  const { return m_Width; }
        uint32_t GetHeight() const { return m_Height; }
        uint32_t GetID()     const { return m_RenderID; }
        TextureFormat GetFormat() const { return m_Format; }

        // Удаление
        void Destroy();

        // Фабричная функция
        static std::unique_ptr<Texture> Create(const std::string& filePath);
        static std::unique_ptr<Texture> Create(
            uint32_t width,
            uint32_t height,
            TextureFormat format = TextureFormat::RGBA
        );

    private:
        // Преобразование формата
        unsigned int GetGLTextureFormat(TextureFormat format) const;

        // Данные
        uint32_t m_RenderID = 0;
        uint32_t m_Width = 0;
        uint32_t m_Height = 0;
        TextureFormat m_Format = TextureFormat::RGBA;
        unsigned char* m_LocalData = nullptr;
        int m_LocalChannels = 0;
    };

} // namespace Engine
