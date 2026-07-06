#include "Material.h"

Material::Material() : m_color(0.8f, 0.8f, 0.8f) {}

void Material::setColor(const QVector3D& color) { m_color = color; }
void Material::setTextureKey(qint64 key) { m_textureKey = key; }
