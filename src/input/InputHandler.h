/**
 * @file InputHandler.h
 * @brief Центральный диспетчер событий ввода, делегирующий их активному контроллеру.
 */

#ifndef INPUT_INPUTHANDLER_H
#define INPUT_INPUTHANDLER_H

#include <memory>
#include <QObject>
#include "input/ICameraController.h"
#include "scene/Scene.h"

/**
 * @class InputHandler
 * @brief Принимает события Qt и передаёт их текущему контроллеру камеры.
 *
 * @details Также хранит указатель на сцену для доступа к камере.
 */
class InputHandler : public QObject {
    Q_OBJECT
public:
    InputHandler(std::shared_ptr<ICameraController> controller);
    ~InputHandler();

    void setController(std::shared_ptr<ICameraController> controller);
    void setScene(std::shared_ptr<Scene> scene) { m_scene = scene; }

    /**
     * @brief Обновляет состояние контроллера (например, движение по клавишам).
     * @param deltaTime Время, прошедшее с предыдущего кадра (в секундах).
     */
    void update(float deltaTime);

    /** Делегирующие методы событий */
    void mousePressEvent(QMouseEvent* event);
    void mouseReleaseEvent(QMouseEvent* event);
    void mouseMoveEvent(QMouseEvent* event);
    void wheelEvent(QWheelEvent* event);
    void keyPressEvent(QKeyEvent* event);
    void keyReleaseEvent(QKeyEvent* event);

    std::shared_ptr<ICameraController> controller() const { return m_controller; }

private:
    std::shared_ptr<ICameraController> m_controller;
    std::shared_ptr<Scene> m_scene;
    QPoint m_lastMousePos; ///< Для вычисления смещения мыши.
};

#endif // INPUT_INPUTHANDLER_H
