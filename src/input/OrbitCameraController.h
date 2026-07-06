/**
 * @file OrbitCameraController.h
 * @brief Орбитальный режим управления камерой вокруг центра сцены.
 */

#ifndef INPUT_ORBITCAMERACONTROLLER_H
#define INPUT_ORBITCAMERACONTROLLER_H

#include "ICameraController.h"
#include <QPoint>
#include <QVector3D>

/**
 * @class OrbitCameraController
 * @brief Вращает камеру вокруг заданной точки (m_target) при зажатой левой кнопке мыши.
 */
class OrbitCameraController : public ICameraController {
public:
    OrbitCameraController(const QVector3D& target = QVector3D(0,0,0),
                          float distance = 10.0f,
                          float sensitivity = 0.2f);

    void update(float deltaTime, Camera& camera) override {} // нет постоянного движения

    void handleMouseMove(int dx, int dy, Camera& camera) override;
    void handleMousePress(QMouseEvent* event, Camera& camera) override;
    void handleMouseRelease(QMouseEvent* event, Camera& camera) override;
    void handleKeyPress(QKeyEvent* event) override {}
    void handleKeyRelease(QKeyEvent* event) override {}

    /** @brief Изменяет расстояние до цели (зум). */
    void handleWheel(int delta, Camera& camera) override;

    void setTarget(const QVector3D& target) { m_target = target; }

private:
    QVector3D m_target;    ///< Точка, вокруг которой вращается камера.
    float m_distance;      ///< Текущее расстояние до цели.
    float m_sensitivity;
    float m_yaw = 0.0f, m_pitch = 45.0f; ///< Углы сферических координат.
    bool m_rotating = false;
    QPoint m_lastPos;
};

#endif
