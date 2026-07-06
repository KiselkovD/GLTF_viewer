#include "Camera.h"
#include <cmath>

Camera::Camera()
    : m_pos(0,0,10), m_up(0,1,0),
      m_fov(45.0), m_aspect(1.0), m_near(0.1), m_far(1000.0),
      m_winWidth(800), m_winHeight(600),
      m_yaw(0.0f), m_pitch(0.0f), m_viewDirty(true), m_frustumDirty(true) {}

Camera::~Camera() {}

void Camera::setPosition(const QVector3D& pos) {
    m_pos = pos;
    m_viewDirty = true;
    markFrustumDirty();
}

void Camera::setRotation(float yaw, float pitch) {
    m_yaw = yaw;
    m_pitch = qBound(-89.0f, pitch, 89.0f);
    m_viewDirty = true;
    markFrustumDirty();
}

void Camera::rotate(float deltaYaw, float deltaPitch) {
    m_yaw += deltaYaw;
    m_pitch += deltaPitch;
    m_pitch = qBound(-89.0f, m_pitch, 89.0f);
    m_viewDirty = true;
}

void Camera::moveForward(float distance) { m_pos += forward() * distance; m_viewDirty = true; }
void Camera::moveRight(float distance)   { m_pos += right() * distance;   m_viewDirty = true; }
void Camera::moveUp(float distance)      { m_pos += QVector3D(0, distance, 0); m_viewDirty = true; }

void Camera::zoom(int delta) {
    const double step = 2.0;
    m_fov = qBound(1.0, m_fov - delta * step / 120.0, 120.0);
    markFrustumDirty();
}

QVector3D Camera::forward() const {
    float yawRad = qDegreesToRadians(m_yaw);
    float pitchRad = qDegreesToRadians(m_pitch);
    return QVector3D(-sin(yawRad) * cos(pitchRad),
                     sin(pitchRad),
                     -cos(yawRad) * cos(pitchRad));
}

QVector3D Camera::right() const {
    QVector3D f = forward();
    QVector3D u = up();
    QVector3D r = QVector3D::crossProduct(f, u).normalized();
    r.setY(0.0f);
    return r.normalized();
}

QVector3D Camera::up() const { return QVector3D(0,1,0); }

void Camera::updateViewMatrix() const {
    if (!m_viewDirty) return;
    QVector3D f = forward();
    QVector3D u = up();
    QVector3D s = QVector3D::crossProduct(f, u).normalized();
    u = QVector3D::crossProduct(s, f);
    m_viewMatrix.setToIdentity();
    m_viewMatrix.lookAt(m_pos, m_pos + f, u);
    m_viewDirty = false;
}

QMatrix4x4 Camera::viewMatrix() const {
    updateViewMatrix();
    return m_viewMatrix;
}

QMatrix4x4 Camera::projectionMatrix() const {
    QMatrix4x4 proj;
    proj.perspective(m_fov, m_aspect, m_near, m_far);
    return proj;
}

void Camera::setProjection(double fov, double aspect, double nearPlane, double farPlane) {
    m_fov = fov;
    m_aspect = aspect;
    m_near = nearPlane;
    m_far = farPlane;
    markFrustumDirty();
}

void Camera::setWinSize(int width, int height) {
    m_winWidth = width;
    m_winHeight = height;
    if (height > 0) m_aspect = (double)width / height;
    markFrustumDirty();
}

void Camera::init() {
    m_yaw = 0.0f;
    m_pitch = 0.0f;
    m_viewDirty = true;
    markFrustumDirty();
}

void Camera::lookAt(const QVector3D& target) {
    QVector3D f = (target - m_pos).normalized();
    QVector3D s = QVector3D::crossProduct(f, QVector3D(0,1,0)).normalized();
    QVector3D u = QVector3D::crossProduct(s, f);
    m_viewMatrix.setToIdentity();
    m_viewMatrix.lookAt(m_pos, target, u);
    m_viewDirty = false;
    markFrustumDirty();
}

std::array<QVector4D, 6> Camera::getFrustumPlanes() const {
    if (!m_frustumDirty) {
        return m_cachedPlanes;
    }

    // Извлекаем плоскости из комбинированной матрицы (projection * view).
    QMatrix4x4 m = projectionMatrix() * viewMatrix();
    QVector4D row0(m(0,0), m(0,1), m(0,2), m(0,3));
    QVector4D row1(m(1,0), m(1,1), m(1,2), m(1,3));
    QVector4D row2(m(2,0), m(2,1), m(2,2), m(2,3));
    QVector4D row3(m(3,0), m(3,1), m(3,2), m(3,3));

    std::array<QVector4D, 6> planes;
    planes[0] = row3 + row0; // left
    planes[1] = row3 - row0; // right
    planes[2] = row3 + row1; // bottom
    planes[3] = row3 - row1; // top
    planes[4] = row3 + row2; // near
    planes[5] = row3 - row2; // far

    // Нормализация плоскостей (коэффициенты A,B,C должны быть единичной длины).
    for (auto& p : planes) {
        float len = QVector3D(p.x(), p.y(), p.z()).length();
        if (len > 1e-6f)
            p /= len;
        else
            p = QVector4D(0, 0, 1, 0); // fallback (редкий случай)
    }

    m_cachedPlanes = planes;
    m_frustumDirty = false;
    return m_cachedPlanes;
}
