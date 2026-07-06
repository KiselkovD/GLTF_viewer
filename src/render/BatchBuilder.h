/**
 * @file BatchBuilder.h
 * @brief Построение "сырых" батчей для рендеринга — группировка мешей по материалу.
 */

#ifndef RENDER_BATCHBUILDER_H
#define RENDER_BATCHBUILDER_H

#include <memory>
#include <vector>
#include "scene/Scene.h"
#include "core/Material.h"

/**
 * @class BatchBuilder
 * @brief Собирает все меши сцены, группирует их по материалу и формирует плоские массивы
 *        вершин и индексов для последующей загрузки в GPU.
 *
 * @details Результатом работы является список RawBatch, каждый из которых содержит
 *          вершины в формате [pos (3), normal (3), texcoord (2)], объединённые индексы
 *          и список суб-мешей (для frustum culling).
 */
class BatchBuilder {
public:
    BatchBuilder();
    ~BatchBuilder();

    /**
     * @brief Структура, описывающая один суб-меш внутри батча.
     */
    struct SubMesh {
        uint32_t baseIndex;   ///< Смещение в общем буфере индексов (в элементах).
        uint32_t indexCount;  ///< Количество индексов для отрисовки.
        QVector3D center;     ///< Центр ограничивающей сферы (для culling).
        float radius;         ///< Радиус ограничивающей сферы.
    };

    /**
     * @brief Сырой батч — ещё не переданный в GPU.
     */
    struct RawBatch {
        std::shared_ptr<Material> material; ///< Общий материал для всех вершин батча.
        std::vector<float> vertexData;      ///< Плоский массив вершин (8 float на вершину).
        std::vector<uint32_t> indexData;    ///< Объединённые индексы.
        std::vector<SubMesh> subMeshes;     ///< Список суб-мешей с их bounding-сферами.
    };

    /**
     * @brief Основной метод построения батчей.
     * @param scene Сцена, из которой извлекаются меши.
     * @return Вектор RawBatch, сгруппированных по материалу.
     */
    std::vector<RawBatch> build(const std::shared_ptr<Scene>& scene);

private:
    /**
     * @brief Вспомогательная структура для сбора мешей из сцены.
     */
    struct MeshInfo {
        Model* model;               ///< Указатель на модель (для трансформации).
        Mesh* mesh;                 ///< Указатель на меш.
        QMatrix4x4 modelMatrix;     ///< Матрица модели (здесь обычно единичная).
    };

    /**
     * @brief Рекурсивно обходит сцену и заполняет список MeshInfo.
     * @param scene Текущая сцена.
     * @param out Выходной вектор, куда добавляются найденные меши.
     */
    void collectMeshesRecursive(const std::shared_ptr<Scene>& scene, std::vector<MeshInfo>& out);
};

#endif // RENDER_BATCHBUILDER_H
