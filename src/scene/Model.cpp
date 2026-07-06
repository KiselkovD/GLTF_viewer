#include "Model.h"

Model::Model() {}

void Model::addMesh(std::shared_ptr<Mesh> mesh) { m_meshes.push_back(mesh); }
void Model::setTransform(const Transform& transform) { m_transform = transform; }
const std::vector<std::shared_ptr<Mesh>>& Model::meshes() const { return m_meshes; }
const Transform& Model::transform() const { return m_transform; }
std::vector<std::shared_ptr<Mesh>>& Model::meshesRef() {
    return m_meshes;
}
