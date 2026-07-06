/**
 * @file TextureManager.h
 * @brief Кэширует текстуры по их ключу (QImage::cacheKey()).
 */

#ifndef RENDER_TEXTUREMANAGER_H
#define RENDER_TEXTUREMANAGER_H

#include <QHash>
#include <QString>
#include <memory>
#include "render/Texture.h"

/**
 * @class TextureManager
 * @brief Предотвращает повторную загрузку одинаковых текстур.
 */
class TextureManager {
public:
    TextureManager();

    /**
     * @brief Возвращает существующую или загружает новую текстуру из QImage.
     */
    std::shared_ptr<Texture> getTexture(const QImage& image);

    /**
     * @brief Возвращает текстуру по сохранённому ключу.
     */
    std::shared_ptr<Texture> getTextureByKey(qint64 key) const;

private:
    QHash<qint64, std::shared_ptr<Texture>> m_cache;
};

#endif // RENDER_TEXTUREMANAGER_H
