#include "SceneManager.h"
#include "io/GLTFLoader.h"
#include <QtConcurrent/QtConcurrent>
#include <QDebug>

SceneManager::SceneManager(QObject* parent)
    : QObject(parent)
    , m_loader(std::make_shared<GLTFLoader>())
{
    m_scene = std::make_shared<Scene>();
    // Добавляем стандартный источник света
    m_scene->addLight(Light(QVector3D(10, 10, 10)));
    setupDefaultScene();
}

SceneManager::~SceneManager() = default;

void SceneManager::setupDefaultScene()
{
    // Здесь можно добавить тестовые объекты для отладки, но пока оставляем пустым.
}

bool SceneManager::loadModel(const QString& filename)
{
    auto result = m_loader->load(filename.toStdString());
    if (!result.success) {
        qWarning() << "Load failed:" << result.errorMessage;
        return false;
    }
    m_scene = result.scene;
    // Если в модели нет источников света, добавляем стандартный
    if (m_scene->lights().empty()) {
        m_scene->addLight(Light(QVector3D(10, 10, 10)));
    }
    setupCameraForSceneInternal(m_scene);
    m_scene->camera().init();
    emit modelLoaded(true, "");
    return true;
}

void SceneManager::loadModelAsync(const QString& filename)
{
    // Отключаем предыдущие соединения, чтобы избежать дублирования
    disconnect(&m_watcher, &QFutureWatcher<LoadResult>::finished, this, &SceneManager::onModelLoaded);

    QFuture<LoadResult> future = QtConcurrent::run([this, filename]() {
        return m_loader->load(filename.toStdString());
    });
    m_watcher.setFuture(future);
    connect(&m_watcher, &QFutureWatcher<LoadResult>::finished, this, &SceneManager::onModelLoaded);
}

void SceneManager::onModelLoaded()
{
    LoadResult result = m_watcher.result();
    if (!result.success) {
        emit modelLoaded(false, result.errorMessage);
        return;
    }
    m_scene = result.scene;
    if (m_scene->lights().empty()) {
        m_scene->addLight(Light(QVector3D(10, 10, 10)));
    }
    setupCameraForSceneInternal(m_scene);
    m_scene->camera().init();
    emit modelLoaded(true, "");
}

void SceneManager::collectAllMeshes(const std::shared_ptr<Scene>& scene, std::vector<const Mesh*>& out)
{
    if (!scene) return;
    for (auto& model : scene->models()) {
        for (auto& mesh : model->meshes()) {
            out.push_back(mesh.get());
        }
    }
    for (auto& sub : scene->subScenes()) {
        collectAllMeshes(sub, out);
    }
}

QVector3D SceneManager::computeSceneCenterInternal(const std::shared_ptr<Scene>& scene) const
{
    QVector3D center(0, 0, 0);
    std::vector<const Mesh*> meshes;
    collectAllMeshes(scene, meshes);
    if (meshes.empty()) return center;
    for (const Mesh* mesh : meshes) {
        center += mesh->center();
    }
    center /= static_cast<float>(meshes.size());
    return center;
}

QVector3D SceneManager::computeSceneCenter() const
{
    return computeSceneCenterInternal(m_scene);
}

void SceneManager::setupCameraForSceneInternal(const std::shared_ptr<Scene>& scene)
{
    std::vector<const Mesh*> meshes;
    collectAllMeshes(scene, meshes);
    if (meshes.empty()) return;

    // Вычисляем общий центр и максимальный радиус для размещения камеры
    QVector3D globalCenter(0, 0, 0);
    float maxRadius = 0.0f;
    for (const Mesh* mesh : meshes) {
        globalCenter += mesh->center();
        maxRadius = std::max(maxRadius, mesh->radius());
    }
    globalCenter /= static_cast<float>(meshes.size());

    // Ставим камеру на расстоянии 3-х радиусов от центра
    scene->camera().setPosition(globalCenter + QVector3D(0, 0, maxRadius * 3.0f));
    scene->camera().setRotation(0, 0);
    // Размер окна будет установлен из OGLWidget при resize
}

void SceneManager::setupCameraForScene()
{
    setupCameraForSceneInternal(m_scene);
}
