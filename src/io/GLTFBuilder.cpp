#include "GLTFBuilder.h"
#include <QDebug>
#include <QQuaternion>
#include <cstring>
#include <numeric>

//-----------------------------------------------------------------------------
// Шаблонный метод readAttribute - чтение атрибутов с учётом разных типов данных.
//-----------------------------------------------------------------------------
template<typename T>
std::vector<T> GLTFBuilder::readAttribute(const tinygltf::Model& model,
                                          const tinygltf::Primitive& prim,
                                          const std::string& attrName,
                                          int expectedType) {
    std::vector<T> result;
    auto it = prim.attributes.find(attrName);
    if (it == prim.attributes.end())
        return result;

    const tinygltf::Accessor& accessor = model.accessors[it->second];
    if (accessor.type != expectedType)
        return result;

    const tinygltf::BufferView& view = model.bufferViews[accessor.bufferView];
    const tinygltf::Buffer& buffer = model.buffers[view.buffer];
    const unsigned char* dataPtr = buffer.data.data() + view.byteOffset + accessor.byteOffset;

    int compCount = 0;
    if (expectedType == TINYGLTF_TYPE_VEC3) compCount = 3;
    else if (expectedType == TINYGLTF_TYPE_VEC2) compCount = 2;
    else if (expectedType == TINYGLTF_TYPE_SCALAR) compCount = 1;
    else return result;

    int stride = accessor.ByteStride(view);
    if (stride <= 0) {
        if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_FLOAT)
            stride = compCount * sizeof(float);
        else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE)
            stride = compCount * sizeof(uint8_t);
        else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT)
            stride = compCount * sizeof(uint16_t);
        else
            return result;
    }

    result.resize(accessor.count);
    for (size_t i = 0; i < accessor.count; ++i) {
        const unsigned char* ptr = dataPtr + i * stride;
        // Обрабатываем разные типы данных с помощью if constexpr
        if constexpr (std::is_same_v<T, QVector3D>) {
            if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_FLOAT) {
                const float* fp = reinterpret_cast<const float*>(ptr);
                result[i] = QVector3D(fp[0], fp[1], fp[2]);
            }
        } else if constexpr (std::is_same_v<T, QVector2D>) {
            float u, v;
            if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_FLOAT) {
                const float* fp = reinterpret_cast<const float*>(ptr);
                u = fp[0]; v = fp[1];
            } else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE && accessor.normalized) {
                const uint8_t* bp = ptr;
                u = bp[0] / 255.0f; v = bp[1] / 255.0f;
            } else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT && accessor.normalized) {
                const uint16_t* sp = reinterpret_cast<const uint16_t*>(ptr);
                u = sp[0] / 65535.0f; v = sp[1] / 65535.0f;
            } else continue;
            result[i] = QVector2D(u, v);
        } else if constexpr (std::is_same_v<T, uint32_t>) {
            if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE)
                result[i] = *ptr;
            else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT)
                result[i] = *reinterpret_cast<const uint16_t*>(ptr);
            else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT)
                result[i] = *reinterpret_cast<const uint32_t*>(ptr);
            else
                continue;
        }
    }
    return result;
}

// Явные инстанциации для используемых типов
template std::vector<QVector3D> GLTFBuilder::readAttribute<QVector3D>(const tinygltf::Model&, const tinygltf::Primitive&, const std::string&, int);
template std::vector<QVector2D> GLTFBuilder::readAttribute<QVector2D>(const tinygltf::Model&, const tinygltf::Primitive&, const std::string&, int);
template std::vector<uint32_t> GLTFBuilder::readAttribute<uint32_t>(const tinygltf::Model&, const tinygltf::Primitive&, const std::string&, int);

//-----------------------------------------------------------------------------
// Вспомогательные методы для матриц
//-----------------------------------------------------------------------------
QMatrix4x4 GLTFBuilder::toQMatrix4x4(const std::vector<double>& m) {
    QMatrix4x4 mat;
    if (m.size() == 16) {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                mat(i, j) = static_cast<float>(m[i * 4 + j]);
    }
    return mat;
}

QMatrix4x4 GLTFBuilder::getLocalMatrix(const tinygltf::Node& node) {
    if (!node.matrix.empty())
        return toQMatrix4x4(node.matrix);
    QMatrix4x4 mat;
    mat.setToIdentity();
    if (!node.translation.empty())
        mat.translate(node.translation[0], node.translation[1], node.translation[2]);
    if (!node.rotation.empty()) {
        QQuaternion q(node.rotation[3], node.rotation[0], node.rotation[1], node.rotation[2]);
        mat.rotate(q);
    }
    if (!node.scale.empty())
        mat.scale(node.scale[0], node.scale[1], node.scale[2]);
    return mat;
}

//-----------------------------------------------------------------------------
// Загрузка текстуры из glTF (поддержка внешних файлов и встроенных данных)
//-----------------------------------------------------------------------------
QImage GLTFBuilder::loadTexture(const tinygltf::Model& model, int textureIndex) {
    if (textureIndex < 0 || textureIndex >= (int)model.textures.size())
        return QImage();
    const auto& tex = model.textures[textureIndex];
    if (tex.source < 0 || tex.source >= (int)model.images.size())
        return QImage();
    const auto& img = model.images[tex.source];
    // Пробуем загрузить по URI
    if (!img.uri.empty()) {
        QImage loaded;
        if (img.uri.rfind("data:", 0) == 0) {
            // data: URI с base64
            size_t comma = img.uri.find(',');
            if (comma != std::string::npos) {
                std::string base64 = img.uri.substr(comma + 1);
                QByteArray data = QByteArray::fromBase64(QByteArray::fromStdString(base64));
                if (loaded.loadFromData(data))
                    return loaded.convertToFormat(QImage::Format_RGBA8888);
            }
        } else {
            // внешний файл
            if (loaded.load(QString::fromStdString(img.uri)))
                return loaded.convertToFormat(QImage::Format_RGBA8888);
        }
    }
    // Если нет URI, используем сырые данные
    if (!img.image.empty() && img.bits == 8) {
        QImage::Format format;
        if (img.component == 4)       format = QImage::Format_RGBA8888;
        else if (img.component == 3)  format = QImage::Format_RGB888;
        else if (img.component == 2)  format = QImage::Format_Grayscale8;
        else return QImage();
        QImage qimage(img.width, img.height, format);
        memcpy(qimage.bits(), img.image.data(), img.image.size());
        return qimage;
    }
    return QImage();
}

//-----------------------------------------------------------------------------
// Формирование ключа материала
//-----------------------------------------------------------------------------
GLTFBuilder::MaterialKey GLTFBuilder::getMaterialKey(const tinygltf::Model& model, int materialIndex) {
    MaterialKey key;
    key.color = QVector3D(0.8f, 0.8f, 0.8f);
    key.texIndex = -1;

    if (materialIndex >= 0 && materialIndex < static_cast<int>(model.materials.size())) {
        const auto& mat = model.materials[materialIndex];
        const auto& pbr = mat.pbrMetallicRoughness;
        if (pbr.baseColorFactor.size() >= 3) {
            key.color = QVector3D(pbr.baseColorFactor[0],
                                  pbr.baseColorFactor[1],
                                  pbr.baseColorFactor[2]);
        }
        if (pbr.baseColorTexture.index >= 0) {
            key.texIndex = pbr.baseColorTexture.index;
        }
    }
    return key;
}

//-----------------------------------------------------------------------------
// Объединение примитивов в один меш (ключевая оптимизация)
//-----------------------------------------------------------------------------
std::shared_ptr<Mesh> GLTFBuilder::mergePrimitives(const tinygltf::Model& model,
                                                   const std::vector<const tinygltf::Primitive*>& primitives,
                                                   const QMatrix4x4& worldMatrix) {
    if (primitives.empty())
        return nullptr;

    // Подсчёт общего количества вершин и индексов для резервирования памяти
    size_t totalVerts = 0;
    size_t totalIndices = 0;
    for (const auto* prim : primitives) {
        auto posData = readAttribute<QVector3D>(model, *prim, "POSITION", TINYGLTF_TYPE_VEC3);
        totalVerts += posData.size();
        if (prim->indices >= 0) {
            const auto& accessor = model.accessors[prim->indices];
            totalIndices += accessor.count;
        } else {
            totalIndices += posData.size();
        }
    }

    if (totalVerts == 0)
        return nullptr;

    std::vector<QVector3D> mergedVerts;
    std::vector<QVector3D> mergedNorms;
    std::vector<QVector2D> mergedUVs;
    std::vector<uint32_t> mergedIndices;
    mergedVerts.reserve(totalVerts);
    mergedNorms.reserve(totalVerts);
    mergedUVs.reserve(totalVerts);
    mergedIndices.reserve(totalIndices);

    uint32_t vertexOffset = 0;
    Material firstMaterial;

    // Проходим по всем примитивам группы
    for (const auto* prim : primitives) {
        auto posData = readAttribute<QVector3D>(model, *prim, "POSITION", TINYGLTF_TYPE_VEC3);
        if (posData.empty()) continue;

        // Читаем UV (нормали прочитаем позже)
        auto uvData = readAttribute<QVector2D>(model, *prim, "TEXCOORD_0", TINYGLTF_TYPE_VEC2);

        // Трансформируем вершины в мировое пространство
        std::vector<QVector3D> transformedVerts;
        transformedVerts.reserve(posData.size());
        for (const auto& v : posData)
            transformedVerts.push_back(worldMatrix.map(v));

        // Дополняем UV, если их меньше
        if (uvData.size() < transformedVerts.size())
            uvData.resize(transformedVerts.size(), QVector2D(0,0));

        mergedVerts.insert(mergedVerts.end(), transformedVerts.begin(), transformedVerts.end());
        mergedUVs.insert(mergedUVs.end(), uvData.begin(), uvData.end());

        // Чтение индексов
        std::vector<uint32_t> idxData;
        if (prim->indices >= 0) {
            const auto& accessor = model.accessors[prim->indices];
            const auto& view = model.bufferViews[accessor.bufferView];
            const auto& buffer = model.buffers[view.buffer];
            const unsigned char* dataPtr = buffer.data.data() + view.byteOffset + accessor.byteOffset;
            int stride = accessor.ByteStride(view);
            if (stride <= 0) {
                if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE)
                    stride = sizeof(uint8_t);
                else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT)
                    stride = sizeof(uint16_t);
                else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT)
                    stride = sizeof(uint32_t);
            }
            idxData.resize(accessor.count);
            for (size_t i = 0; i < accessor.count; ++i) {
                const unsigned char* ptr = dataPtr + i * stride;
                if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE)
                    idxData[i] = *ptr;
                else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT)
                    idxData[i] = *reinterpret_cast<const uint16_t*>(ptr);
                else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT)
                    idxData[i] = *reinterpret_cast<const uint32_t*>(ptr);
            }
            // Проверка на выход индексов за пределы
            if (!idxData.empty()) {
                uint32_t maxIdx = *std::max_element(idxData.begin(), idxData.end());
                if (maxIdx >= posData.size()) {
                    qWarning() << "Index out of range in merge, skipping primitive";
                    continue;
                }
            }
        } else {
            // Если индексов нет, используем последовательные
            idxData.resize(transformedVerts.size());
            std::iota(idxData.begin(), idxData.end(), 0);
        }

        // Смещаем индексы на текущий сдвиг и добавляем в общий массив
        for (uint32_t idx : idxData)
            mergedIndices.push_back(idx + vertexOffset);

        vertexOffset += static_cast<uint32_t>(transformedVerts.size());

        // Запоминаем материал первого примитива (все примитивы в группе имеют один материал)
        if (firstMaterial.color() == QVector3D(0.8f,0.8f,0.8f) && !firstMaterial.hasTexture()) {
            if (prim->material >= 0) {
                const auto& matData = model.materials[prim->material];
                const auto& pbr = matData.pbrMetallicRoughness;
                if (pbr.baseColorFactor.size() >= 3) {
                    firstMaterial.setColor(QVector3D(pbr.baseColorFactor[0],
                                                     pbr.baseColorFactor[1],
                                                     pbr.baseColorFactor[2]));
                }
                if (pbr.baseColorTexture.index >= 0) {
                    QImage texImg = loadTexture(model, pbr.baseColorTexture.index);
                    if (!texImg.isNull())
                        firstMaterial.setTextureKey(texImg.cacheKey());
                }
            }
        }
    }

    if (mergedVerts.empty() || mergedIndices.empty())
        return nullptr;

    // ----- Генерация нормалей по геометрии (если в glTF их не было) -----
    mergedNorms.assign(mergedVerts.size(), QVector3D(0, 0, 0));
    for (size_t i = 0; i < mergedIndices.size(); i += 3) {
        uint32_t i0 = mergedIndices[i];
        uint32_t i1 = mergedIndices[i + 1];
        uint32_t i2 = mergedIndices[i + 2];
        const QVector3D& v0 = mergedVerts[i0];
        const QVector3D& v1 = mergedVerts[i1];
        const QVector3D& v2 = mergedVerts[i2];
        QVector3D edge1 = v1 - v0;
        QVector3D edge2 = v2 - v0;
        // Вычисляем нормаль грани (порядок edge2, edge1 даёт правильное направление)
        QVector3D normal = QVector3D::crossProduct(edge2, edge1);
        // Усредняем нормали по вершинам
        mergedNorms[i0] += normal;
        mergedNorms[i1] += normal;
        mergedNorms[i2] += normal;
    }
    // Нормализуем все нормали
    for (auto& n : mergedNorms) {
        float len = n.length();
        if (len > 1e-6f)
            n /= len;
        else
            n = QVector3D(0, 0, 1);
    }

    // Если матрица содержит отражение (det < 0), инвертируем нормали
    float det = worldMatrix.determinant();
    if (det < 0.0f) {
        for (auto& n : mergedNorms)
            n = -n;
        qDebug() << "mergePrimitives: inverted normals due to negative determinant";
    }

    auto mesh = std::make_shared<Mesh>();
    mesh->setVertices(mergedVerts);
    mesh->setNormals(mergedNorms);
    mesh->setTexcoords(mergedUVs);
    mesh->setIndices(mergedIndices);
    mesh->setMaterial(firstMaterial);
    mesh->computeBoundingBox();
    return mesh;
}

//-----------------------------------------------------------------------------
// Обработка узла (рекурсивная)
//-----------------------------------------------------------------------------
void GLTFBuilder::processNode(const tinygltf::Model& model, int nodeIndex,
                              const QMatrix4x4& parentTransform,
                              std::shared_ptr<Scene> scene) {
    const auto& node = model.nodes[nodeIndex];
    QMatrix4x4 localMatrix = getLocalMatrix(node);
    QMatrix4x4 worldMatrix = parentTransform * localMatrix;

    if (node.mesh >= 0) {
        const auto& mesh = model.meshes[node.mesh];

        // Собираем только треугольные примитивы
        std::vector<const tinygltf::Primitive*> validPrimitives;
        for (const auto& prim : mesh.primitives) {
            if (prim.mode != TINYGLTF_MODE_TRIANGLES) {
                qDebug() << "  Skipping non-triangle primitive, mode =" << prim.mode;
                continue;
            }
            auto posData = readAttribute<QVector3D>(model, prim, "POSITION", TINYGLTF_TYPE_VEC3);
            if (posData.empty()) {
                qDebug() << "  No POSITION data, skipping primitive";
                continue;
            }
            validPrimitives.push_back(&prim);
        }

        if (validPrimitives.empty())
            return;

        // Группировка по материалу (ключ — цвет + текстура)
        std::map<MaterialKey, std::vector<const tinygltf::Primitive*>> groups;
        for (const auto* prim : validPrimitives) {
            MaterialKey key = getMaterialKey(model, prim->material);
            groups[key].push_back(prim);
        }

        // Для каждой группы создаём один Model (один узел → один Model)
        auto modelObj = std::make_shared<Model>();
        bool hasMesh = false;

        for (auto& group : groups) {
            auto mergedMesh = mergePrimitives(model, group.second, worldMatrix);
            if (mergedMesh) {
                modelObj->addMesh(mergedMesh);
                hasMesh = true;
            }
        }

        if (hasMesh) {
            // Вершины уже трансформированы в мировое пространство, поэтому модель имеет единичную трансформацию
            scene->addModel(modelObj);
        }
    }

    // Рекурсивно обрабатываем дочерние узлы
    for (int child : node.children)
        processNode(model, child, worldMatrix, scene);
}

//-----------------------------------------------------------------------------
// build – главный метод построения сцены
//-----------------------------------------------------------------------------
std::shared_ptr<Scene> GLTFBuilder::build(const tinygltf::Model& model) {
    auto rootScene = std::make_shared<Scene>();
    rootScene->setVisible(true);

    if (model.scenes.empty())
        return rootScene;

    // Обрабатываем каждую glTF-сцену как под-сцену
    for (size_t i = 0; i < model.scenes.size(); ++i) {
        const auto& sceneData = model.scenes[i];
        auto subScene = std::make_shared<Scene>();
        QMatrix4x4 identity;
        identity.setToIdentity();
        for (int nodeIdx : sceneData.nodes) {
            processNode(model, nodeIdx, identity, subScene);
        }
        if (!subScene->models().empty()) {
            rootScene->addSubScene(subScene);
        }
    }

    return rootScene;
}
