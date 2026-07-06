#include "TextureManager.h"
#include <QDebug>

TextureManager::TextureManager() {}

std::shared_ptr<Texture> TextureManager::getTexture(const QImage& image) {
    if (image.isNull()) return nullptr;
    qint64 key = image.cacheKey();
    auto it = m_cache.find(key);
    if (it != m_cache.end())
        return it.value();
    auto tex = std::make_shared<Texture>();
    if (!tex->loadFromImage(image)) {
        qWarning() << "Failed to load texture from image";
        return nullptr;
    }
    m_cache.insert(key, tex);
    return tex;
}

std::shared_ptr<Texture> TextureManager::getTextureByKey(qint64 key) const {
    return m_cache.value(key, nullptr);
}
