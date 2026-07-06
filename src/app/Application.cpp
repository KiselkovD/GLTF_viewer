#include "Application.h"
#include "app/SceneManager.h"
#include "app/RendererInitializer.h"
#include "app/ControllerManager.h"

Application::Application(QPointer<OGLWidget> widget)
    : QObject(nullptr)
    , m_widget(widget)
{
    // Создаём менеджеры в порядке зависимостей
    m_sceneManager = std::make_shared<SceneManager>(this);
    m_controllerManager = std::make_shared<ControllerManager>(m_sceneManager);
    m_rendererInit = std::make_shared<RendererInitializer>();

    if (m_widget) {
        m_widget->setInputHandler(m_controllerManager->inputHandler());
        m_widget->setScene(m_sceneManager->scene());
    }

    // Подключаем внутренний слот для реакции на загрузку сцены
    connect(m_sceneManager.get(), &SceneManager::modelLoaded,
            this, &Application::onSceneLoaded);

    // Пересылаем сигнал наружу
    connect(m_sceneManager.get(), &SceneManager::modelLoaded,
            this, &Application::modelLoaded);
}

Application::~Application() = default;

void Application::loadModelAsync(const QString& filename)
{
    m_sceneManager->loadModelAsync(filename);
}

bool Application::loadModel(const QString& filename)
{
    return m_sceneManager->loadModel(filename);
}

void Application::setControllerType(ControllerType type)
{
    m_controllerManager->setControllerType(type);
}

void Application::initializeOpenGL()
{
    // Инициализация рендерера, шейдеров и менеджера текстур
    m_rendererInit->initialize(m_widget);

    // Передаём сцену в рендерер
    if (m_widget) {
        auto renderer = m_rendererInit->renderer();
        if (renderer) {
            renderer->setScene(m_sceneManager->scene());
        }
    }
}

std::shared_ptr<Scene> Application::scene() const
{
    return m_sceneManager ? m_sceneManager->scene() : nullptr;
}

void Application::onSceneLoaded(bool success, const QString& errorMessage)
{
    if (!success)
        return;

    auto scene = m_sceneManager->scene();
    if (!scene)
        return;

    // 1. Обновить сцену в InputHandler (для доступа к камере)
    if (m_controllerManager) {
        auto inputHandler = m_controllerManager->inputHandler();
        if (inputHandler) {
            inputHandler->setScene(scene);
        }
    }

    // 2. Обновить сцену в рендерере и пометить батчи как грязные (для перестроения)
    if (m_rendererInit) {
        auto renderer = m_rendererInit->renderer();
        if (renderer) {
            renderer->setScene(scene);
            renderer->markDirty();
        }
    }

    // 3. Обновить сцену в виджете
    if (m_widget) {
        m_widget->setScene(scene);
    }
}
