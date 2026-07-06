/**
 * @file Application.h
 * @brief Главный класс приложения, координирующий работу менеджеров сцены, рендерера и контроллеров.
 */

#ifndef APP_APPLICATION_H
#define APP_APPLICATION_H

#include <memory>
#include <QObject>
#include <QPointer>
#include "widgets/OGLWidget.h"
#include "app/ControllerType.h"

class SceneManager;
class RendererInitializer;
class ControllerManager;

/**
 * @class Application
 * @brief Центральный узел приложения, связывающий OpenGL-виджет, сцену, рендеринг и ввод.
 */
class Application : public QObject {
    Q_OBJECT
public:
    /**
     * @brief Конструктор.
     * @param widget Указатель на OpenGL-виджет, с которым будет работать приложение.
     */
    explicit Application(QPointer<OGLWidget> widget);
    ~Application() override;

    /**
     * @brief Асинхронно загружает 3D-модель из файла.
     * @param filename Путь к файлу (.glb или .gltf).
     */
    void loadModelAsync(const QString& filename);

    /**
     * @brief Синхронно загружает модель.
     * @param filename Путь к файлу.
     * @return true при успехе, иначе false.
     */
    bool loadModel(const QString& filename);

    /**
     * @brief Переключает режим управления камерой.
     * @param type FPS или Orbit.
     */
    void setControllerType(ControllerType type);

    /**
     * @brief Инициализирует OpenGL-ресурсы (шейдеры, текстуры, рендерер).
     */
    void initializeOpenGL();

    /**
     * @brief Возвращает текущую сцену.
     */
    std::shared_ptr<Scene> scene() const;

    /** Доступ к внутренним менеджерам (для связи) */
    std::shared_ptr<SceneManager> sceneManager() const { return m_sceneManager; }
    std::shared_ptr<RendererInitializer> rendererInitializer() const { return m_rendererInit; }
    std::shared_ptr<ControllerManager> controllerManager() const { return m_controllerManager; }

signals:
    /**
     * @brief Сигнал об окончании загрузки модели.
     * @param success true, если загрузка прошла успешно.
     * @param errorMessage Текст ошибки (если success == false).
     */
    void modelLoaded(bool success, const QString& errorMessage);

private slots:
    /** @brief Слот, вызываемый при завершении асинхронной загрузки. */
    void onSceneLoaded(bool success, const QString& errorMessage);

private:
    QPointer<OGLWidget> m_widget;

    std::shared_ptr<SceneManager> m_sceneManager;
    std::shared_ptr<RendererInitializer> m_rendererInit;
    std::shared_ptr<ControllerManager> m_controllerManager;
};

#endif // APP_APPLICATION_H
