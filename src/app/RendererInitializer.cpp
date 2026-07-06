#include "RendererInitializer.h"
#include "render/ShaderProgram.h"
#include "render/TextureManager.h"
#include "render/SceneRenderer.h"
#include <QFile>
#include <QDebug>

QString RendererInitializer::readShaderFile(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open shader file:" << path;
        return {};
    }
    return QString::fromUtf8(file.readAll());
}

RendererInitializer::RendererInitializer() = default;
RendererInitializer::~RendererInitializer() = default;

void RendererInitializer::initialize(OGLWidget* widget, bool lightingEnabled)
{
    m_lightingEnabled = lightingEnabled;
    m_shader = std::make_shared<ShaderProgram>();

    QString vertexSrc = readShaderFile(":/shaders/vertex.glsl");
    QString fragmentSrc = readShaderFile(":/shaders/fragment.glsl");

    // Если освещение включено, добавляем define в фрагментный шейдер
    if (m_lightingEnabled) {
        QString define = "#define ENABLE_LIGHTING\n";
        int versionPos = fragmentSrc.indexOf("#version");
        if (versionPos != -1) {
            int endLine = fragmentSrc.indexOf('\n', versionPos);
            if (endLine != -1) {
                fragmentSrc.insert(endLine + 1, define);
            } else {
                fragmentSrc += "\n" + define;
            }
        } else {
            fragmentSrc = define + fragmentSrc;
        }
    }

    if (!m_shader->loadFromSource(vertexSrc, fragmentSrc)) {
        qCritical() << "Shader compilation failed!";
        return;
    }
    qDebug() << "Shaders compiled and linked successfully.";

    m_texManager = std::make_shared<TextureManager>();
    m_renderer = std::make_shared<SceneRenderer>(m_shader, m_texManager);
    m_renderer->init();
    widget->setSceneRenderer(m_renderer);
}
