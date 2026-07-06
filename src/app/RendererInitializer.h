/**
 * @file RendererInitializer.h
 * @brief Отвечает за инициализацию OpenGL-ресурсов: шейдеров, текстурного менеджера и рендерера.
 */

#ifndef APP_RENDERERINITIALIZER_H
#define APP_RENDERERINITIALIZER_H

#include <memory>
#include <QString>
#include "widgets/OGLWidget.h"

class ShaderProgram;
class TextureManager;
class SceneRenderer;

/**
 * @class RendererInitializer
 * @brief Выполняет однократную инициализацию рендеринговых компонентов после создания OpenGL-контекста.
 */
class RendererInitializer {
public:
    RendererInitializer();
    ~RendererInitializer();

    /**
     * @brief Инициализирует шейдеры, менеджер текстур и создаёт SceneRenderer.
     * @param widget Указатель на OGLWidget, в который будет установлен рендерер.
     * @param lightingEnabled Включать ли освещение (добавляет #define в шейдер).
     */
    void initialize(OGLWidget* widget, bool lightingEnabled = true);

    /** @brief Возвращает созданный шейдер. */
    std::shared_ptr<ShaderProgram> shader() const { return m_shader; }
    /** @brief Возвращает менеджер текстур. */
    std::shared_ptr<TextureManager> textureManager() const { return m_texManager; }
    /** @brief Возвращает рендерер сцены. */
    std::shared_ptr<SceneRenderer> renderer() const { return m_renderer; }

private:
    std::shared_ptr<ShaderProgram> m_shader;
    std::shared_ptr<TextureManager> m_texManager;
    std::shared_ptr<SceneRenderer> m_renderer;
    bool m_lightingEnabled = true;

    /**
     * @brief Вспомогательный метод для чтения текста шейдера из ресурсов Qt.
     * @param путь к файлу (например, ":/shaders/vertex.glsl")
     * @return строка с содержимым шейдера.
     */
    QString readShaderFile(const QString& path);
};

#endif // APP_RENDERERINITIALIZER_H
