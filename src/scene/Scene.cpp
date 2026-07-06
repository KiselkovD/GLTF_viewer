#include "Scene.h"

Scene::Scene() {}

void Scene::addModel(std::shared_ptr<Model> model) {
    m_models.push_back(model);
    m_statsDirty = true;
}
void Scene::addLight(const Light& light) { m_lights.push_back(light); }
Camera& Scene::camera() { return m_camera; }
const std::vector<std::shared_ptr<Model>>& Scene::models() const { return m_models; }
const std::vector<Light>& Scene::lights() const { return m_lights; }

void Scene::addSubScene(std::shared_ptr<Scene> subScene) {
    m_subScenes.push_back(subScene);
    m_statsDirty = true;
}

void Scene::updateStatistics() {
    if (!m_statsDirty) return;
    size_t verts = 0, idx = 0;
    std::function<void(Scene*)> count = [&](Scene* s) {
        for (auto& model : s->m_models) {
            for (auto& mesh : model->meshes()) {
                verts += mesh->vertices().size();
                idx += mesh->indices().size();
            }
        }
        for (auto& sub : s->m_subScenes) {
            count(sub.get());
        }
    };
    count(this);
    m_cachedVertexCount = verts;
    m_cachedIndexCount = idx;
    m_statsDirty = false;
}

size_t Scene::vertexCount() const {
    const_cast<Scene*>(this)->updateStatistics();
    return m_cachedVertexCount;
}

size_t Scene::indexCount() const {
    const_cast<Scene*>(this)->updateStatistics();
    return m_cachedIndexCount;
}
