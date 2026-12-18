// ============================================================================
// Texture.cpp — Реализация текстуры
// ============================================================================
// Загрузка изображений через STB image.
// Создание OpenGL текстур с поддержкой mipmaps и различных форматов.
// ============================================================================

#include "Texture.h"
#include "core/Log.h"
#include "stb/stb_image.h"
#include <glad/gl.h>

namespace Engine {

    // ========================================================================
    // Конструкторы
    // ========================================================================

    Texture::Texture()
    {
        glGenTextures(1, &m_RenderID);
        CORE_INFO("Создана пустая текстура: {0}", m_RenderID);
    }

    Texture::Texture(const std::string& filePath)
    {
        LoadFromFile(filePath);
    }

    Texture::Texture(uint32_t width, uint32_t height, TextureFormat format)
        : m_Width(width), m_Height(height), m_Format(format)
    {
        glGenTextures(1, &m_RenderID);
        CORE_INFO("Создана пустая текстура {0}x{1}: {2}", width, height, m_RenderID);

        // Заполняем белым цветом
        int channels = (format == TextureFormat::RGBA) ? 4 : 3;
        std::vector<unsigned char> data(width * height * channels, 255);

        glBindTexture(GL_TEXTURE_2D, m_RenderID);
        glTexImage2D(
            GL_TEXTURE_2D, 0,
            GetGLTextureFormat(format),
            width, height, 0,
            GetGLTextureFormat(format),
            GL_UNSIGNED_BYTE, data.data()
        );
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    Texture::~Texture()
    {
        Destroy();
    }

    // ========================================================================
    // Загрузка из файла
    // ========================================================================

    void Texture::LoadFromFile(const std::string& filePath)
    {
        CORE_INFO("Загрузка текстуры: {0}", filePath);

        // STB загруает в формате RGB(A)
        stbi_set_flip_vertically_on_load(1); // flipped Y для OpenGL
        m_LocalData = stbi_load(
            filePath.c_str(),
            &m_Width, &m_Height, &m_LocalChannels, 0
        );

        if (!m_LocalData)
        {
            CORE_ERROR("Не удалось загрузить текстуру: {0}", filePath);
            CORE_ERROR("STB Error: {0}", stbi_failure_reason());
            return;
        }

        // Определяем формат по количеству каналов
        if (m_LocalChannels == 4)
            m_Format = TextureFormat::RGBA;
        else if (m_LocalChannels == 3)
            m_Format = TextureFormat::RGB;
        else if (m_LocalChannels == 2)
            m_Format = TextureFormat::RG;
        else
            m_Format = TextureFormat::R;

        // Создаём OpenGL текстуру
        glGenTextures(1, &m_RenderID);
        glBindTexture(GL_TEXTURE_2D, m_RenderID);

        glTexImage2D(
            GL_TEXTURE_2D, 0,
            GetGLTextureFormat(m_Format),
            m_Width, m_Height, 0,
            GetGLTextureFormat(m_Format),
            GL_UNSIGNED_BYTE, m_LocalData
        );

        // Mipmaps и настройки
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        CORE_INFO("Текстура загружена: {0}x{1} ({2} channels), ID={3}",
            m_Width, m_Height, m_LocalChannels, m_RenderID);
    }

    // ========================================================================
    // Загрузка из памяти
    // ========================================================================

    void Texture::LoadFromMemory(
        const void* data,
        uint32_t size,
        uint32_t width,
        uint32_t height,
        TextureFormat format
    )
    {
        m_Width = width;
        m_Height = height;
        m_Format = format;

        glGenTextures(1, &m_RenderID);
        glBindTexture(GL_TEXTURE_2D, m_RenderID);

        glTexImage2D(
            GL_TEXTURE_2D, 0,
            GetGLTextureFormat(format),
            width, height, 0,
            GetGLTextureFormat(format),
            GL_UNSIGNED_BYTE, data
        );

        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        CORE_INFO("Текстура из памяти: {0}x{1}, ID={2}", width, height, m_RenderID);
    }

    // ========================================================================
    // Bind / Destroy
    // ========================================================================

    void Texture::Bind(uint32_t slot) const
    {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, m_RenderID);
    }

    void Texture::Unbind() const
    {
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture::Destroy()
    {
        if (m_RenderID != 0)
        {
            glDeleteTextures(1, &m_RenderID);
            m_RenderID = 0;
        }
        if (m_LocalData)
        {
            stbi_image_free(m_LocalData);
            m_LocalData = nullptr;
        }
        m_Width = 0;
        m_Height = 0;
    }

    // ========================================================================
    // Вспомогательные
    // ========================================================================

    unsigned int Texture::GetGLTextureFormat(TextureFormat format) const
    {
        switch (format)
        {
            case TextureFormat::RGBA:  return GL_RGBA;
            case TextureFormat::RGB:   return GL_RGB;
            case TextureFormat::RG:    return GL_RG;
            case TextureFormat::R:     return GL_RED;
            case TextureFormat::Depth: return GL_DEPTH_COMPONENT;
            default:                   return GL_RGBA;
        }
    }

    // ========================================================================
    // Фабрика
    // ========================================================================

    std::unique_ptr<Texture> Texture::Create(const std::string& filePath)
    {
        return std::make_unique<Texture>(filePath);
    }

    std::unique_ptr<Texture> Texture::Create(
        uint32_t width,
        uint32_t height,
        TextureFormat format
    )
    {
        return std::make_unique<Texture>(width, height, format);
    }

} // namespace Engine
