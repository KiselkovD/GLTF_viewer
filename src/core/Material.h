/**
 * @file Material.h
 * @brief Описывает цвет и текстуру материала.
 */

#ifndef CORE_MATERIAL_H
#define CORE_MATERIAL_H

#include <QVector3D>
#include <QImage>
#include <memory>

class Texture; // forward declaration

/**
 * @class Material
 * @brief Содержит цвет и ключ текстуры (для поиска в TextureManager).
 */
class Material {
public:
    Material();

    void setColor(const QVector3D& color);
    void setTextureKey(qint64 key);

    bool hasTexture() const { return m_textureKey != 0; }
    QVector3D color() const { return m_color; }
    qint64 textureKey() const { return m_textureKey; }

private:
    QVector3D m_color;
    qint64 m_textureKey = 0; ///< 0 означает отсутствие текстуры.
};

#endif // CORE_MATERIAL_H
