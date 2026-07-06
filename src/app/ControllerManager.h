/**
 * @file ControllerManager.h
 * @brief Управление выбором активного контроллера камеры.
 */

#ifndef APP_CONTROLLERMANAGER_H
#define APP_CONTROLLERMANAGER_H

#include <memory>
#include "input/InputHandler.h"
#include "input/ICameraController.h"
#include "app/ControllerType.h"

class SceneManager;

/**
 * @class ControllerManager
 * @brief Создаёт и переключает контроллеры камеры (FPS / Orbit).
 */
class ControllerManager {
public:
    ControllerManager(std::shared_ptr<SceneManager> sceneManager);
    ~ControllerManager();

    /**
     * @brief Устанавливает тип контроллера.
     * @param type FPS или Orbit.
     */
    void setControllerType(ControllerType type);

    /** @brief Возвращает обработчик ввода, связанный с текущим контроллером. */
    std::shared_ptr<InputHandler> inputHandler() const { return m_inputHandler; }

private:
    std::shared_ptr<SceneManager> m_sceneManager;
    std::shared_ptr<InputHandler> m_inputHandler;
    ControllerType m_currentType = ControllerType::FPS;

    /** @brief Создаёт контроллер заданного типа и устанавливает его в InputHandler. */
    void createController(ControllerType type);
};

#endif // APP_CONTROLLERMANAGER_H
