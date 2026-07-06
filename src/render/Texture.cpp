#include "Texture.h"
#include <QDebug>

Texture::Texture() {}
Texture::~Texture() = default;

bool Texture::loadFromImage(const QImage& image) {
    if (image.isNull()) return false;
    QImage texImg = image.convertToFormat(QImage::Format_RGBA8888).mirrored();
    m_texture = std::make_unique<QOpenGLTexture>(texImg);
    m_texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    m_texture->setMagnificationFilter(QOpenGLTexture::Linear);
    m_texture->setWrapMode(QOpenGLTexture::Repeat);
    return true;
}

void Texture::bind(int unit) {
    if (m_texture) {
        m_texture->bind(unit);
    }
}

void Texture::release() {
    if (m_texture) m_texture->release();
}
