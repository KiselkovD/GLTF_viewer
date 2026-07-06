#include "Mesh.h"
#include <algorithm>
#include <cmath>

Mesh::Mesh() : m_radius(1.0f) {}

void Mesh::setVertices(const std::vector<QVector3D>& verts) { m_vertices = verts; }
void Mesh::setNormals(const std::vector<QVector3D>& norms) { m_normals = norms; }
void Mesh::setTexcoords(const std::vector<QVector2D>& uvs) { m_texcoords = uvs; }
void Mesh::setIndices(const std::vector<uint32_t>& idx) { m_indices = idx; }
void Mesh::setMaterial(const Material& mat) { m_material = mat; }

const std::vector<QVector3D>& Mesh::vertices() const { return m_vertices; }
const std::vector<QVector3D>& Mesh::normals() const { return m_normals; }
const std::vector<QVector2D>& Mesh::texcoords() const { return m_texcoords; }
const std::vector<uint32_t>& Mesh::indices() const { return m_indices; }
const Material& Mesh::material() const { return m_material; }

void Mesh::computeBoundingBox() {
    if (m_vertices.empty()) {
        m_center = QVector3D(0,0,0);
        m_radius = 1.0f;
        return;
    }
    QVector3D minV = m_vertices[0], maxV = m_vertices[0];
    for (const auto& v : m_vertices) {
        minV.setX(std::min(minV.x(), v.x()));
        minV.setY(std::min(minV.y(), v.y()));
        minV.setZ(std::min(minV.z(), v.z()));
        maxV.setX(std::max(maxV.x(), v.x()));
        maxV.setY(std::max(maxV.y(), v.y()));
        maxV.setZ(std::max(maxV.z(), v.z()));
    }
    m_center = (minV + maxV) * 0.5f;
    m_radius = (maxV - minV).length() * 0.5f;
    if (m_radius < 1e-6f) m_radius = 1.0f;
}
