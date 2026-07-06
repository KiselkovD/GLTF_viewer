/**
 * @file GLTFBuilder.h
 * @brief Преобразует внутреннее представление tinygltf::Model в иерархию Scene/Model/Mesh.
 */

#ifndef IO_GLTFBUILDER_H
#define IO_GLTFBUILDER_H

#include <tiny_gltf.h>
#include <memory>
#include <vector>
#include <map>
#include "scene/Scene.h"

/**
 * @class GLTFBuilder
 * @brief Строит сцену из данных glTF, группируя примитивы по материалам и объединяя их в один меш.
 */
class GLTFBuilder {
public:
    /**
     * @brief Основной метод построения сцены.
     * @param model Загруженная модель tinygltf.
     * @return Указатель на корневую сцену.
     */
    std::shared_ptr<Scene> build(const tinygltf::Model& model);

private:
    /**
     * @brief Ключ для группировки примитивов по материалу (цвет + индекс текстуры).
     */
    struct MaterialKey {
        QVector3D color;
        int texIndex; // -1 если нет текстуры

        bool operator<(const MaterialKey& other) const {
            if (color.x() != other.color.x()) return color.x() < other.color.x();
            if (color.y() != other.color.y()) return color.y() < other.color.y();
            if (color.z() != other.color.z()) return color.z() < other.color.z();
            return texIndex < other.texIndex;
        }
    };

    /**
     * @brief Рекурсивная обработка узла glTF.
     * @param model Исходная модель.
     * @param nodeIndex Индекс узла.
     * @param parentTransform Матрица трансформации родителя.
     * @param scene Целевая сцена (под-сцена), куда добавляются модели.
     */
    void processNode(const tinygltf::Model& model, int nodeIndex,
                     const QMatrix4x4& parentTransform,
                     std::shared_ptr<Scene> scene);

    /**
     * @brief Шаблонный метод для чтения атрибутов (позиции, нормали, UV, индексы).
     */
    template<typename T>
    std::vector<T> readAttribute(const tinygltf::Model& model,
                                 const tinygltf::Primitive& prim,
                                 const std::string& attrName,
                                 int expectedType);

    /**
     * @brief Загружает текстуру из модели (поддерживает встроенные данные и внешние файлы).
     * @return QImage, преобразованная в RGBA8888.
     */
    QImage loadTexture(const tinygltf::Model& model, int textureIndex);

    /** @brief Преобразует массив double в QMatrix4x4. */
    QMatrix4x4 toQMatrix4x4(const std::vector<double>& m);
    /** @brief Вычисляет локальную матрицу узла из translation/rotation/scale или matrix. */
    QMatrix4x4 getLocalMatrix(const tinygltf::Node& node);

    /** @brief Формирует ключ материала для примитива. */
    MaterialKey getMaterialKey(const tinygltf::Model& model, int materialIndex);

    /**
     * @brief Объединяет несколько примитивов с одинаковым материалом в один меш.
     * @param worldMatrix Матрица трансформации узла (применяется к вершинам).
     * @return Указатель на объединённый Mesh.
     */
    std::shared_ptr<Mesh> mergePrimitives(const tinygltf::Model& model,
                                          const std::vector<const tinygltf::Primitive*>& primitives,
                                          const QMatrix4x4& worldMatrix);
};

#endif // IO_GLTFBUILDER_H
