/**
 * @file Scene.h
 * @brief Корневой контейнер сцены: модели, источники света, камера, под-сцены.
 */

#ifndef SCENE_SCENE_H
#define SCENE_SCENE_H

#include <vector>
#include <memory>
#include "core/Camera.h"
#include "scene/Model.h"
#include "scene/Light.h"

/**
 * @class Scene
 * @brief Представляет всю сцену, включая иерархию под-сцен.
 */
class Scene {
public:
    Scene();

    void addModel(std::shared_ptr<Model> model);
    void addLight(const Light& light);
    Camera& camera();

    const std::vector<std::shared_ptr<Model>>& models() const;
    const std::vector<Light>& lights() const;

    /** Под-сцены (для поддержки нескольких glTF-сцен). */
    void addSubScene(std::shared_ptr<Scene> subScene);
    const std::vector<std::shared_ptr<Scene>>& subScenes() const { return m_subScenes; }

    void setVisible(bool visible) { m_visible = visible; }
    bool isVisible() const { return m_visible; }

    /** Кэшированная статистика (вершины/индексы). */
    size_t vertexCount() const;
    size_t indexCount() const;
    void updateStatistics();

private:
    std::vector<std::shared_ptr<Model>> m_models;
    std::vector<Light> m_lights;
    Camera m_camera;

    std::vector<std::shared_ptr<Scene>> m_subScenes;
    bool m_visible = true;

    mutable size_t m_cachedVertexCount = 0;
    mutable size_t m_cachedIndexCount = 0;
    mutable bool m_statsDirty = true;
};

#endif // SCENE_SCENE_H
