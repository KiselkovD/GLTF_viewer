/**
 * @file Model.h
 * @brief Логическая группа мешей с общей трансформацией.
 */

#ifndef SCENE_MODEL_H
#define SCENE_MODEL_H

#include <vector>
#include <memory>
#include "core/Transform.h"
#include "scene/Mesh.h"

/**
 * @class Model
 * @brief Соответствует узлу glTF, содержит один или несколько мешей.
 */
class Model {
public:
    Model();

    void addMesh(std::shared_ptr<Mesh> mesh);
    void setTransform(const Transform& transform);

    const std::vector<std::shared_ptr<Mesh>>& meshes() const;
    std::vector<std::shared_ptr<Mesh>>& meshesRef(); // для изменения
    const Transform& transform() const;

private:
    std::vector<std::shared_ptr<Mesh>> m_meshes;
    Transform m_transform;
};

#endif // SCENE_MODEL_H
