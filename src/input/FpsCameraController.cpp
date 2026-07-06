#include "FpsCameraController.h"
#include <QCursor>

FpsCameraController::FpsCameraController(float sensitivity, float speed)
    : m_sensitivity(sensitivity), m_speed(speed) {}

void FpsCameraController::update(float deltaTime, Camera& camera) {
    float dist = m_speed * deltaTime;
    if (m_keyW) camera.moveForward(dist);
    if (m_keyS) camera.moveForward(-dist);
    if (m_keyA) camera.moveRight(-dist);
    if (m_keyD) camera.moveRight(dist);
    if (m_keySpace) camera.moveUp(dist);
    if (m_keyShift) camera.moveUp(-dist);
}

void FpsCameraController::handleMouseMove(int dx, int dy, Camera& camera) {
    if (m_mouseCaptured)
        camera.rotate(-dx * m_sensitivity, -dy * m_sensitivity);
}

void FpsCameraController::handleMousePress(QMouseEvent* event, Camera&) {}

void FpsCameraController::handleMouseRelease(QMouseEvent* event, Camera&) {}

void FpsCameraController::handleKeyPress(QKeyEvent* event) {
    switch (event->key()) {
        case Qt::Key_W: m_keyW = true; break;
        case Qt::Key_A: m_keyA = true; break;
        case Qt::Key_S: m_keyS = true; break;
        case Qt::Key_D: m_keyD = true; break;
        case Qt::Key_Space: m_keySpace = true; break;
        case Qt::Key_Shift: m_keyShift = true; break;
        default: break;
    }
}

void FpsCameraController::handleKeyRelease(QKeyEvent* event) {
    switch (event->key()) {
        case Qt::Key_W: m_keyW = false; break;
        case Qt::Key_A: m_keyA = false; break;
        case Qt::Key_S: m_keyS = false; break;
        case Qt::Key_D: m_keyD = false; break;
        case Qt::Key_Space: m_keySpace = false; break;
        case Qt::Key_Shift: m_keyShift = false; break;
        default: break;
    }
}

void FpsCameraController::handleWheel(int delta, Camera& camera) {
    camera.zoom(delta);
}
