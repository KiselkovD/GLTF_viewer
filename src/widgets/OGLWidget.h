/**
 * @file OGLWidget.h
 * @brief OpenGL-виджет, отображающий сцену и обрабатывающий ввод.
 */

#ifndef WIDGETS_OGLWIDGET_H
#define WIDGETS_OGLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <memory>
#include "scene/Scene.h"
#include "render/SceneRenderer.h"
#include "input/InputHandler.h"
#include <QElapsedTimer>
#include <QPointer>

class Application;

/**
 * @class OGLWidget
 * @brief Основной виджет рендеринга, управляет циклом обновления и событиями.
 */
class OGLWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core {
    Q_OBJECT
public:
    explicit OGLWidget(QWidget *parent = nullptr);
    ~OGLWidget();

    void setScene(std::shared_ptr<Scene> scene);
    void setSceneRenderer(std::shared_ptr<SceneRenderer> renderer);
    void setInputHandler(std::shared_ptr<InputHandler> inputHandler);
    void setApplication(QPointer<Application> app) { m_app = app; }

    int fps() const { return m_fps; }
    std::shared_ptr<SceneRenderer> renderer() const { return m_renderer; }

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    std::shared_ptr<Scene> m_scene;
    std::shared_ptr<SceneRenderer> m_renderer;
    std::shared_ptr<InputHandler> m_inputHandler;
    QTimer* m_updateTimer;
    QPointer<Application> m_app = nullptr;
    QElapsedTimer m_frameTimer;

    int m_frameCount = 0;
    int m_fps = 0;
    qint64 m_lastFpsUpdate = 0;
};

#endif // WIDGETS_OGLWIDGET_H
