/**
 * @file Texture.h
 * @brief Управление текстурой OpenGL.
 */

#ifndef RENDER_TEXTURE_H
#define RENDER_TEXTURE_H

#include <QOpenGLTexture>
#include <QImage>
#include <memory>

/**
 * @class Texture
 * @brief Загружает QImage в GPU и предоставляет методы bind/release.
 */
class Texture {
public:
    Texture();
    ~Texture();

    // Запрещаем копирование, разрешаем перемещение.
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&&) = default;
    Texture& operator=(Texture&&) = default;

    /**
     * @brief Загружает изображение в текстуру.
     * @param image Исходное изображение.
     * @return true при успехе.
     */
    bool loadFromImage(const QImage& image);

    /**
     * @brief Активирует текстурный юнит и привязывает текстуру.
     * @param unit Номер текстурного юнита (0 по умолчанию).
     */
    void bind(int unit = 0);

    void release();

private:
    std::unique_ptr<QOpenGLTexture> m_texture;
};

#endif // RENDER_TEXTURE_H
