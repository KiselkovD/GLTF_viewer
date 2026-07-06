#include "Transform.h"

Transform::Transform() : m_position(0,0,0), m_rotation(1,0,0,0), m_scale(1,1,1) {}

void Transform::setPosition(const QVector3D& pos) { m_position = pos; }
void Transform::setRotation(const QQuaternion& rot) { m_rotation = rot; }
void Transform::setScale(const QVector3D& scale) { m_scale = scale; }

QMatrix4x4 Transform::matrix() const {
    QMatrix4x4 mat;
    mat.setToIdentity();
    mat.translate(m_position);
    mat.rotate(m_rotation);
    mat.scale(m_scale);
    return mat;
}
