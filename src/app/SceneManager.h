/**
 * @file SceneManager.h
 * @brief Управление загрузкой моделей и состоянием сцены.
 */

#ifndef APP_SCENEMANAGER_H
#define APP_SCENEMANAGER_H

#include <QObject>
#include <QFutureWatcher>
#include <memory>
#include "scene/Scene.h"
#include "io/IModelLoader.h"
#include "io/LoadResult.h"

/**
 * @class SceneManager
 * @brief Отвечает за загрузку моделей (синхронную/асинхронную), хранение текущей сцены,
 *        а также вычисление её центра для настройки камеры.
 */
class SceneManager : public QObject {
    Q_OBJECT
public:
    explicit SceneManager(QObject* parent = nullptr);
    ~SceneManager() override;

    /**
     * @brief Асинхронная загрузка модели.
     * @param filename Путь к файлу.
     */
    void loadModelAsync(const QString& filename);

    /**
     * @brief Синхронная загрузка модели (блокирует поток).
     * @param filename Путь к файлу.
     * @return true при успехе.
     */
    bool loadModel(const QString& filename);

    /** @brief Возвращает указатель на текущую сцену. */
    std::shared_ptr<Scene> scene() const { return m_scene; }

    /** @brief Настраивает камеру так, чтобы она охватывала всю сцену. */
    void setupCameraForScene();

    /** @brief Вычисляет центр всех мешей сцены (используется для орбитального контроллера). */
    QVector3D computeSceneCenter() const;

signals:
    /** @brief Сигнал об окончании загрузки. */
    void modelLoaded(bool success, const QString& errorMessage);

private slots:
    /** @brief Обработчик завершения асинхронной загрузки. */
    void onModelLoaded();

private:
    std::shared_ptr<Scene> m_scene;
    std::shared_ptr<IModelLoader> m_loader;
    QFutureWatcher<LoadResult> m_watcher;

    void setupDefaultScene();

    /** Рекурсивно собирает все меши из сцены и под-сцен. */
    static void collectAllMeshes(const std::shared_ptr<Scene>& scene, std::vector<const Mesh*>& out);

    /** Внутренняя реализация вычисления центра. */
    QVector3D computeSceneCenterInternal(const std::shared_ptr<Scene>& scene) const;

    /** Внутренняя реализация настройки камеры. */
    void setupCameraForSceneInternal(const std::shared_ptr<Scene>& scene);
};

#endif // APP_SCENEMANAGER_H
