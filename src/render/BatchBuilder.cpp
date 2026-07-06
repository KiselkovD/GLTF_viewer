#include "BatchBuilder.h"
#include "render/ShaderProgram.h"
#include <QHash>
#include <QDebug>

// Внутренняя структура ключа для группировки по материалу.
struct MaterialKey {
    qint64 texKey;      // 0, если текстуры нет.
    QVector3D color;

    bool operator==(const MaterialKey& other) const {
        return texKey == other.texKey && color == other.color;
    }
};

// Хеш-функция для QHash
inline uint qHash(const MaterialKey& key, uint seed = 0) {
    return qHash(key.texKey, seed) ^
           qHash(key.color.x(), seed) ^
           qHash(key.color.y(), seed) ^
           qHash(key.color.z(), seed);
}

BatchBuilder::BatchBuilder() = default;
BatchBuilder::~BatchBuilder() = default;

void BatchBuilder::collectMeshesRecursive(const std::shared_ptr<Scene>& scene, std::vector<MeshInfo>& out) {
    if (!scene || !scene->isVisible()) return;

    for (auto& model : scene->models()) {
        QMatrix4x4 mat = model->transform().matrix();
        for (auto& mesh : model->meshes()) {
            out.push_back({model.get(), mesh.get(), mat});
        }
    }
    for (auto& sub : scene->subScenes()) {
        collectMeshesRecursive(sub, out);
    }
}

std::vector<BatchBuilder::RawBatch> BatchBuilder::build(const std::shared_ptr<Scene>& scene) {
    std::vector<RawBatch> result;
    if (!scene) return result;

    // 1. Сбор всех мешей (с учётом видимости).
    std::vector<MeshInfo> allMeshes;
    collectMeshesRecursive(scene, allMeshes);
    if (allMeshes.empty()) return result;

    // 2. Группировка по материалу с использованием QHash.
    // Ключ — MaterialKey, значение — вектор мешей с этим материалом.
    QHash<MaterialKey, std::vector<MeshInfo>> groups;
    for (auto& info : allMeshes) {
        const Material& mat = info.mesh->material();
        MaterialKey key;
        key.texKey = mat.hasTexture() ? mat.textureKey() : 0;
        key.color = mat.color();
        groups[key].push_back(info);
    }

    result.reserve(groups.size());

    // 3. Для каждой группы формируем RawBatch.
    for (auto it = groups.begin(); it != groups.end(); ++it) {
        const auto& infos = it.value();
        RawBatch batch;
        // Запоминаем материал (берём из первого меша группы).
        batch.material = std::make_shared<Material>();
        if (!infos.empty()) {
            batch.material->setColor(infos[0].mesh->material().color());
            batch.material->setTextureKey(infos[0].mesh->material().textureKey());
        }

        // Предварительный подсчёт объёмов.
        size_t totalVerts = 0, totalIndices = 0;
        for (auto& info : infos) {
            totalVerts += info.mesh->vertices().size();
            totalIndices += info.mesh->indices().size();
        }

        batch.vertexData.reserve(totalVerts * 8); // 8 float на вершину
        batch.indexData.reserve(totalIndices);
        batch.subMeshes.reserve(infos.size());

        uint32_t vertexOffset = 0;

        // Заполняем данные для каждого меша.
        for (auto& info : infos) {
            const auto& mesh = *info.mesh;
            const auto& verts = mesh.vertices();
            const auto& norms = mesh.normals();
            const auto& uvs = mesh.texcoords();
            const auto& idx = mesh.indices();

            // Копируем вершины: позиция, нормаль, UV.
            for (size_t i = 0; i < verts.size(); ++i) {
                const auto& p = verts[i];
                batch.vertexData.push_back(p.x());
                batch.vertexData.push_back(p.y());
                batch.vertexData.push_back(p.z());

                QVector3D n = (i < norms.size()) ? norms[i] : QVector3D(0, 0, 1);
                batch.vertexData.push_back(n.x());
                batch.vertexData.push_back(n.y());
                batch.vertexData.push_back(n.z());

                QVector2D uv = (i < uvs.size()) ? uvs[i] : QVector2D(0, 0);
                batch.vertexData.push_back(uv.x());
                batch.vertexData.push_back(uv.y());
            }

            // Копируем индексы со смещением.
            for (uint32_t idxVal : idx) {
                batch.indexData.push_back(idxVal + vertexOffset);
            }

            // Сохраняем суб-меш для frustum culling.
            SubMesh sub;
            sub.baseIndex = static_cast<uint32_t>(batch.indexData.size() - idx.size());
            sub.indexCount = static_cast<uint32_t>(idx.size());
            sub.center = mesh.center();
            sub.radius = mesh.radius();
            batch.subMeshes.push_back(sub);

            vertexOffset += static_cast<uint32_t>(verts.size());
        }

        result.push_back(std::move(batch));
    }

    return result;
}
