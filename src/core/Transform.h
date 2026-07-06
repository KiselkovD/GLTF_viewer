/**
 * @file Transform.h
 * @brief Трансформация (положение, поворот, масштаб) модели.
 */

#ifndef CORE_TRANSFORM_H
#define CORE_TRANSFORM_H

#include <QVector3D>
#include <QQuaternion>
#include <QMatrix4x4>

/**
 * @class Transform
 * @brief Хранит компоненты трансформации и строит матрицу модели.
 */
class Transform {
public:
    Transform();

    void setPosition(const QVector3D& pos);
    void setRotation(const QQuaternion& rot);
    void setScale(const QVector3D& scale);

    /** @brief Возвращает матрицу модели (translate * rotate * scale). */
    QMatrix4x4 matrix() const;

private:
    QVector3D m_position;
    QQuaternion m_rotation;
    QVector3D m_scale;
};

#endif // CORE_TRANSFORM_H
