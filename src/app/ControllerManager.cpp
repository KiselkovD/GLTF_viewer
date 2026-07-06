#include "ControllerManager.h"
#include "input/FpsCameraController.h"
#include "input/OrbitCameraController.h"
#include "app/SceneManager.h"

ControllerManager::ControllerManager(std::shared_ptr<SceneManager> sceneManager)
    : m_sceneManager(sceneManager)
{
    // По умолчанию создаём FPS-контроллер.
    auto controller = std::make_shared<FpsCameraController>();
    m_inputHandler = std::make_shared<InputHandler>(controller);
    m_inputHandler->setScene(m_sceneManager->scene());
}

ControllerManager::~ControllerManager() = default;

void ControllerManager::setControllerType(ControllerType type)
{
    m_currentType = type;
    createController(type);
}

void ControllerManager::createController(ControllerType type)
{
    std::shared_ptr<ICameraController> newCtrl;
    if (type == ControllerType::FPS) {
        newCtrl = std::make_shared<FpsCameraController>();
    } else { // Orbit
        auto orbit = std::make_shared<OrbitCameraController>();
        // Устанавливаем центр сцены как точку вращения.
        orbit->setTarget(m_sceneManager->computeSceneCenter());
        newCtrl = orbit;
    }
    m_inputHandler->setController(newCtrl);
}
