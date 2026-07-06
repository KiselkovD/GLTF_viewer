/**
 * @file SceneRenderer.h
 * @brief Рендерер сцены — управляет GL-батчами, frustum culling, отрисовкой.
 */

#ifndef RENDER_SCENERENDERER_H
#define RENDER_SCENERENDERER_H

#include <memory>
#include <vector>
#include <array>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QElapsedTimer>
#include "scene/Scene.h"
#include "render/ShaderProgram.h"
#include "render/TextureManager.h"
#include "render/RenderOptions.h"
#include "render/BatchBuilder.h"

/**
 * @class SceneRenderer
 * @brief Выполняет рендеринг сцены с использованием батчей, frustum culling и настроек.
 *
 * @details Содержит список GLBatch (уже загруженных в GPU). При изменении сцены
 *          батчи перестраиваются (помечаются dirty). Поддерживает каркасный режим,
 *          отключение освещения и culling.
 */
class SceneRenderer : protected QOpenGLFunctions_3_3_Core {
public:
    SceneRenderer(std::shared_ptr<ShaderProgram> shader, std::shared_ptr<TextureManager> texManager);
    ~SceneRenderer();

    /**
     * @brief Устанавливает сцену для рендеринга.
     * @param scene Новая сцена.
     */
    void setScene(std::shared_ptr<Scene> scene);

    /**
     * @brief Основной метод отрисовки кадра.
     */
    void render();

    /**
     * @brief Устанавливает опции рендеринга.
     */
    void setOptions(const RenderOptions& options);

    /**
     * @brief Возвращает ссылку на текущие опции (для изменения).
     */
    RenderOptions& options();

    /**
     * @brief Инициализирует OpenGL-функции.
     */
    void init();

    /**
     * @brief Помечает батчи как требующие перестроения (вызывается после изменения сцены).
     */
    void markDirty() { m_batchesDirty = true; }

private:
    /**
     * @brief GL-батч — уже загруженные в GPU буферы.
     */
    struct GLBatch {
        std::shared_ptr<Material> material;
        std::unique_ptr<QOpenGLVertexArrayObject> vao;
        std::unique_ptr<QOpenGLBuffer> vbo;
        std::unique_ptr<QOpenGLBuffer> ibo;
        std::vector<BatchBuilder::SubMesh> subMeshes;
    };

    /**
     * @brief Создаёт GLBatch из RawBatch.
     */
    GLBatch createGLBatch(const BatchBuilder::RawBatch& data);

    std::shared_ptr<Scene> m_scene;
    std::shared_ptr<ShaderProgram> m_shader;
    std::shared_ptr<TextureManager> m_texManager;
    std::unique_ptr<BatchBuilder> m_batchBuilder;
    RenderOptions m_options;

    bool m_glInitialized = false;
    bool m_batchesDirty = true;
    std::vector<GLBatch> m_batches;

    // Для профилирования рендеринга.
    QElapsedTimer m_renderTimer;
    qint64 m_renderMaxTime = 0;
    qint64 m_renderIntervalStart = 0;

    void applyOptions();
    void rebuildBatches();

    /**
     * @brief Проверяет, пересекается ли сфера с frustum'ом камеры.
     * @return true, если сфера видима (или частично видима).
     */
    bool isSphereInFrustum(const QVector3D& center, float radius, const std::array<QVector4D, 6>& planes) const;
};

#endif // RENDER_SCENERENDERER_H
