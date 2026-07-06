#include "Light.h"

Light::Light(const QVector3D& pos, const QVector3D& color, float intensity)
    : m_position(pos), m_color(color), m_intensity(intensity) {}

QVector3D Light::position() const { return m_position; }
QVector3D Light::color() const { return m_color; }
float Light::intensity() const { return m_intensity; }
