/**
 * @file Light.h
 * @brief Класс источника света (позиция, цвет, интенсивность).
 */

#ifndef SCENE_LIGHT_H
#define SCENE_LIGHT_H

#include <QVector3D>

class Light {
public:
    Light(const QVector3D& pos = QVector3D(10,10,10),
          const QVector3D& color = QVector3D(1,1,1),
          float intensity = 1.0f);
    QVector3D position() const;
    QVector3D color() const;
    float intensity() const;

private:
    QVector3D m_position;
    QVector3D m_color;
    float m_intensity;
};

#endif // SCENE_LIGHT_H
