/**
 * @file Mesh.h
 * @brief Геометрический меш с вершинами, нормалями, UV, индексами и материалом.
 */

#ifndef SCENE_MESH_H
#define SCENE_MESH_H

#include <QVector3D>
#include <QVector2D>
#include <vector>
#include <cstdint>
#include "core/Material.h"

/**
 * @class Mesh
 * @brief Хранит данные геометрии и ограничивающую сферу.
 */
class Mesh {
public:
    Mesh();

    void setVertices(const std::vector<QVector3D>& verts);
    void setNormals(const std::vector<QVector3D>& norms);
    void setTexcoords(const std::vector<QVector2D>& uvs);
    void setIndices(const std::vector<uint32_t>& idx);
    void setMaterial(const Material& mat);

    const std::vector<QVector3D>& vertices() const;
    const std::vector<QVector3D>& normals() const;
    const std::vector<QVector2D>& texcoords() const;
    const std::vector<uint32_t>& indices() const;
    const Material& material() const;

    /** @brief Вычисляет ограничивающую сферу. */
    void computeBoundingBox();

    QVector3D center() const { return m_center; }
    float radius() const { return m_radius; }

private:
    std::vector<QVector3D> m_vertices;
    std::vector<QVector3D> m_normals;
    std::vector<QVector2D> m_texcoords;
    std::vector<uint32_t> m_indices;
    Material m_material;
    QVector3D m_center;
    float m_radius;
};

#endif // SCENE_MESH_H
