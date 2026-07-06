/**
 * @file FpsCameraController.h
 * @brief Режим управления камерой от первого лица (FPS).
 */

#ifndef INPUT_FPSCAMERACONTROLLER_H
#define INPUT_FPSCAMERACONTROLLER_H

#include "input/ICameraController.h"
#include <QPoint>

/**
 * @class FpsCameraController
 * @brief Реализует управление камерой с помощью WASD + мышь (захват курсора).
 */
class FpsCameraController : public ICameraController {
public:
    FpsCameraController(float sensitivity = 0.2f, float speed = 5.0f);

    /** @brief Обрабатывает постоянное движение по клавишам. */
    void update(float deltaTime, Camera& camera) override;

    /** @brief Вращает камеру при движении мыши (если захват включён). */
    void handleMouseMove(int dx, int dy, Camera& camera) override;

    void handleMousePress(QMouseEvent* event, Camera& camera) override;
    void handleMouseRelease(QMouseEvent* event, Camera& camera) override;

    void handleKeyPress(QKeyEvent* event) override;
    void handleKeyRelease(QKeyEvent* event) override;

    /** @brief Изменяет FOV (зум). */
    void handleWheel(int delta, Camera& camera) override;

    void setMouseCaptured(bool captured) { m_mouseCaptured = captured; }

private:
    float m_sensitivity; ///< Чувствительность мыши.
    float m_speed;       ///< Скорость перемещения.

    // Флаги нажатых клавиш.
    bool m_mouseCaptured = false;
    bool m_keyW = false, m_keyA = false, m_keyS = false, m_keyD = false;
    bool m_keySpace = false, m_keyShift = false;
    QPoint m_lastMousePos;
};

#endif // INPUT_FPSCAMERACONTROLLER_H
