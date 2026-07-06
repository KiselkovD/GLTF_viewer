#include "InputHandler.h"
#include <QMouseEvent>
#include <QKeyEvent>

InputHandler::InputHandler(std::shared_ptr<ICameraController> controller)
    : m_controller(controller) {}

InputHandler::~InputHandler() {}

void InputHandler::setController(std::shared_ptr<ICameraController> controller) {
    m_controller = controller;
}

void InputHandler::update(float deltaTime) {
    if (m_controller && m_scene)
        m_controller->update(deltaTime, m_scene->camera());
}

void InputHandler::mousePressEvent(QMouseEvent* event) {
    m_lastMousePos = event->pos();
    if (m_controller && m_scene)
        m_controller->handleMousePress(event, m_scene->camera());
}

void InputHandler::mouseMoveEvent(QMouseEvent* event) {
    if (m_controller && m_scene) {
        QPoint delta = event->pos() - m_lastMousePos;
        m_controller->handleMouseMove(delta.x(), delta.y(), m_scene->camera());
        m_lastMousePos = event->pos();
    }
}

void InputHandler::wheelEvent(QWheelEvent* event) {
    if (m_controller && m_scene)
        m_controller->handleWheel(event->angleDelta().y(), m_scene->camera());
}

void InputHandler::keyPressEvent(QKeyEvent* event) {
    if (m_controller)
        m_controller->handleKeyPress(event);
}

void InputHandler::keyReleaseEvent(QKeyEvent* event) {
    if (m_controller)
        m_controller->handleKeyRelease(event);
}

void InputHandler::mouseReleaseEvent(QMouseEvent* event) {
    if (m_controller && m_scene)
        m_controller->handleMouseRelease(event, m_scene->camera());
}
