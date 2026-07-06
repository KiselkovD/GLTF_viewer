#include "OrbitCameraController.h"
#include <QtMath>

OrbitCameraController::OrbitCameraController(const QVector3D& target, float distance, float sensitivity)
    : m_target(target), m_distance(distance), m_sensitivity(sensitivity) {}

void OrbitCameraController::handleMousePress(QMouseEvent* event, Camera&) {
    if (event->button() == Qt::LeftButton) {
        m_rotating = true;
        m_lastPos = event->pos();
    }
}

void OrbitCameraController::handleMouseRelease(QMouseEvent* event, Camera&) {
    if (event->button() == Qt::LeftButton) {
        m_rotating = false;
    }
}

void OrbitCameraController::handleMouseMove(int dx, int dy, Camera& camera) {
    if (!m_rotating) return;
    m_yaw += dx * m_sensitivity;
    m_pitch += dy * m_sensitivity;
    m_pitch = qBound(-89.0f, m_pitch, 89.0f);

    float yawRad = qDegreesToRadians(m_yaw);
    float pitchRad = qDegreesToRadians(m_pitch);
    QVector3D offset(
        m_distance * cos(pitchRad) * sin(yawRad),
        m_distance * sin(pitchRad),
        m_distance * cos(pitchRad) * cos(yawRad)
    );
    camera.setPosition(m_target + offset);
    camera.lookAt(m_target);
}

void OrbitCameraController::handleWheel(int delta, Camera&) {
    m_distance = qMax(0.1f, m_distance - delta * 0.05f);
}
