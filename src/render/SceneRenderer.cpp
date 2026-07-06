#include "SceneRenderer.h"
#include "render/ShaderUniforms.h"
#include <QDebug>
#include <algorithm>

SceneRenderer::SceneRenderer(std::shared_ptr<ShaderProgram> shader, std::shared_ptr<TextureManager> texManager)
    : m_shader(shader)
    , m_texManager(texManager)
    , m_batchBuilder(std::make_unique<BatchBuilder>())
{
}

SceneRenderer::~SceneRenderer() = default;

void SceneRenderer::init()
{
    if (!m_glInitialized) {
        initializeOpenGLFunctions();
        m_glInitialized = true;
        qDebug() << "OpenGL functions initialized";
    }
}

void SceneRenderer::setScene(std::shared_ptr<Scene> scene)
{
    m_scene = scene;
    m_batchesDirty = true; // при смене сцены нужно перестроить батчи
}

void SceneRenderer::setOptions(const RenderOptions& options)
{
    m_options = options;
}

RenderOptions& SceneRenderer::options()
{
    return m_options;
}

void SceneRenderer::applyOptions()
{
    // Включаем/выключаем каркасный режим.
    if (m_options.wireframe)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // Включаем/выключаем отсечение задних граней.
    if (m_options.cullFace)
        glEnable(GL_CULL_FACE);
    else
        glDisable(GL_CULL_FACE);
}

bool SceneRenderer::isSphereInFrustum(const QVector3D& center, float radius, const std::array<QVector4D, 6>& planes) const
{
    // Для каждой плоскости frustum проверяем расстояние от центра сферы до плоскости.
    // Если расстояние + радиус < 0, сфера полностью вне frustum.
    for (const auto& p : planes) {
        float dist = QVector3D::dotProduct(center, QVector3D(p.x(), p.y(), p.z())) + p.w();
        if (dist + radius < 0.0f)
            return false;
    }
    return true;
}

void SceneRenderer::rebuildBatches()
{
    if (!m_scene || !m_shader || !m_glInitialized) {
        m_batches.clear();
        m_batchesDirty = false;
        return;
    }

    // Получаем сырые батчи из BatchBuilder.
    auto batchDataList = m_batchBuilder->build(m_scene);
    m_batches.clear();
    m_batches.reserve(batchDataList.size());

    // Преобразуем каждый RawBatch в GLBatch (загрузка в GPU).
    for (auto& data : batchDataList) {
        m_batches.push_back(createGLBatch(data));
    }

    m_batchesDirty = false;
}

SceneRenderer::GLBatch SceneRenderer::createGLBatch(const BatchBuilder::RawBatch& data)
{
    GLBatch batch;
    batch.material = data.material;
    batch.subMeshes = data.subMeshes;

    // Создаём VAO.
    batch.vao = std::make_unique<QOpenGLVertexArrayObject>();
    batch.vao->create();
    batch.vao->bind();

    // VBO для вершин.
    batch.vbo = std::make_unique<QOpenGLBuffer>(QOpenGLBuffer::VertexBuffer);
    batch.vbo->create();
    batch.vbo->bind();
    batch.vbo->allocate(data.vertexData.data(),
                        static_cast<int>(data.vertexData.size() * sizeof(float)));

    // IBO для индексов.
    batch.ibo = std::make_unique<QOpenGLBuffer>(QOpenGLBuffer::IndexBuffer);
    batch.ibo->create();
    batch.ibo->bind();
    batch.ibo->allocate(data.indexData.data(),
                        static_cast<int>(data.indexData.size() * sizeof(uint32_t)));

    // Настройка атрибутов вершинного шейдера.
    int stride = 8 * sizeof(float);
    m_shader->bind();
    int posLoc = m_shader->attributeLocation(ShaderAttributes::Position);
    int normLoc = m_shader->attributeLocation(ShaderAttributes::Normal);
    int texLoc = m_shader->attributeLocation(ShaderAttributes::TexCoord);

    if (posLoc != -1) {
        m_shader->setAttributeBuffer(posLoc, GL_FLOAT, 0, 3, stride);
        m_shader->enableAttributeArray(posLoc);
    }
    if (normLoc != -1) {
        m_shader->setAttributeBuffer(normLoc, GL_FLOAT, 3 * sizeof(float), 3, stride);
        m_shader->enableAttributeArray(normLoc);
    }
    if (texLoc != -1) {
        m_shader->setAttributeBuffer(texLoc, GL_FLOAT, 6 * sizeof(float), 2, stride);
        m_shader->enableAttributeArray(texLoc);
    }
    m_shader->release();

    batch.vao->release();
    batch.vbo->release();
    batch.ibo->release();

    return batch;
}

void SceneRenderer::render() {
    if (!m_scene || !m_shader || !m_texManager || !m_glInitialized) {
        qWarning() << "render: missing resources";
        return;
    }

    // Инициализация таймера для профилирования.
    if (!m_renderTimer.isValid()) {
        m_renderTimer.start();
        m_renderIntervalStart = 0;
    }

    // При необходимости перестраиваем батчи.
    QElapsedTimer rebuildTimer;
    rebuildTimer.start();

    if (m_batchesDirty) {
        rebuildBatches();
        qDebug() << "rebuildBatches took" << rebuildTimer.elapsed() << "ms";
    }

    // Применяем опции рендеринга и очищаем буферы.
    applyOptions();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (m_batches.empty())
        return;

    // Замер времени рендера для профилирования.
    qint64 frameStart = m_renderTimer.elapsed();
    Camera& cam = m_scene->camera();
    if (cam.projectionMatrix().isIdentity()) {
        qWarning() << "render: camera projection is identity";
        return;
    }

    // Получаем матрицы и позиции.
    QMatrix4x4 view = cam.viewMatrix();
    QMatrix4x4 proj = cam.projectionMatrix();
    QVector3D viewPos = cam.position();

    // Берём первый источник света (или стандартный).
    QVector3D lightPos(10, 10, 10);
    if (!m_scene->lights().empty())
        lightPos = m_scene->lights()[0].position();

    // Плоскости frustum для culling.
    std::array<QVector4D, 6> planes = cam.getFrustumPlanes();

    // Привязываем шейдер один раз на всю сцену.
    m_shader->bind();

    // Устанавливаем общие uniform'ы.
    m_shader->setUniform(ShaderUniforms::ViewMatrix, view);
    m_shader->setUniform(ShaderUniforms::ProjectionMatrix, proj);
    m_shader->setUniform(ShaderUniforms::ViewPos, viewPos);
    m_shader->setUniform(ShaderUniforms::LightPos, lightPos);
    m_shader->setUniform(ShaderUniforms::UseLighting, m_options.lighting ? 1 : 0);

    // Модельная матрица единична, т.к. вершины уже в мировом пространстве.
    QMatrix4x4 identity;
    identity.setToIdentity();
    m_shader->setUniform(ShaderUniforms::ModelMatrix, identity);
    m_shader->setUniform(ShaderUniforms::NormalMatrix, identity.normalMatrix());

    // Проход по всем батчам.
    for (const auto& batch : m_batches) {
        // Настройка материала и текстуры.
        const Material& mat = *batch.material;
        m_shader->setUniform(ShaderUniforms::ObjectColor, mat.color());
        bool hasTex = mat.hasTexture();
        m_shader->setUniform(ShaderUniforms::UseTexture, hasTex ? 1 : 0);
        if (hasTex) {
            auto tex = m_texManager->getTextureByKey(mat.textureKey());
            if (tex) {
                tex->bind(0);
                m_shader->setUniform(ShaderUniforms::TextureSampler, 0);
            }
        }

        batch.vao->bind();

        // Отрисовка суб-мешей с frustum culling.
        for (const auto& sub : batch.subMeshes) {
            if (!isSphereInFrustum(sub.center, sub.radius, planes))
                continue; // невидимый суб-меш — пропускаем
            glDrawElements(GL_TRIANGLES,
                           sub.indexCount,
                           GL_UNSIGNED_INT,
                           reinterpret_cast<void*>(sub.baseIndex * sizeof(uint32_t)));
        }

        batch.vao->release();
    }

    m_shader->release();

    // Профилирование: замер максимального времени кадра за последние 4 секунды.
    qint64 renderTime = m_renderTimer.elapsed() - frameStart;
    if (renderTime > m_renderMaxTime)
        m_renderMaxTime = renderTime;

    if (m_renderTimer.elapsed() - m_renderIntervalStart >= 4000) {
        if (m_renderMaxTime > 0) {
            qDebug() << "Max render time in 4s:" << m_renderMaxTime << "ms";
        }
        m_renderMaxTime = 0;
        m_renderIntervalStart = m_renderTimer.elapsed();
    }

    // Проверка ошибок OpenGL (для отладки).
    GLenum err = glGetError();
    if (err != GL_NO_ERROR)
        qWarning() << "OpenGL error:" << err;
}
