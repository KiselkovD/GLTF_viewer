#include "OGLWidget.h"
#include "app/Application.h"
#include "input/FpsCameraController.h"
#include <QTimer>
#include <QMouseEvent>
#include <QKeyEvent>

OGLWidget::OGLWidget(QWidget *parent)
    : QOpenGLWidget(parent) {
    //QSurfaceFormat format;
    //format.setSwapInterval(0);
    //setFormat(format);

    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    m_updateTimer = new QTimer(this);
    connect(m_updateTimer, &QTimer::timeout, this, QOverload<>::of(&OGLWidget::update));
    m_updateTimer->start(16); // ~60 fps
    m_frameTimer.start();
    m_lastFpsUpdate = m_frameTimer.elapsed();
}

OGLWidget::~OGLWidget() {
    makeCurrent();
    m_renderer.reset();
    m_scene.reset();
    doneCurrent();
}

void OGLWidget::setScene(std::shared_ptr<Scene> scene) { m_scene = scene; }
void OGLWidget::setSceneRenderer(std::shared_ptr<SceneRenderer> renderer) { m_renderer = renderer; }
void OGLWidget::setInputHandler(std::shared_ptr<InputHandler> inputHandler) { m_inputHandler = inputHandler; }

void OGLWidget::initializeGL() {
    initializeOpenGLFunctions();
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    if (m_app) {
        m_app->initializeOpenGL();
    }
}

void OGLWidget::paintGL() {
    // Вычисляем deltaTime
    static qint64 lastTime = m_frameTimer.elapsed();
    qint64 currentTime = m_frameTimer.elapsed();
    float deltaTime = (currentTime - lastTime) / 1000.0f;
    lastTime = currentTime;

    // Обновляем камеру по клавишам
    if (m_inputHandler) {
        m_inputHandler->update(deltaTime);
    }

    if (m_renderer && m_scene) {
        m_renderer->render();
    }

    // Подсчёт FPS
    m_frameCount++;
    if (currentTime - m_lastFpsUpdate >= 1000) {
        m_fps = m_frameCount;
        m_frameCount = 0;
        m_lastFpsUpdate = currentTime;
    }
}

void OGLWidget::resizeGL(int w, int h) {
    QOpenGLWidget::resizeGL(w, h);
    if (m_scene)
        m_scene->camera().setWinSize(w, h);
}

void OGLWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        setFocus();
        if (m_inputHandler) {
            m_inputHandler->mousePressEvent(event);
        }
        auto ctrl = m_inputHandler->controller();
        if (auto fps = std::dynamic_pointer_cast<FpsCameraController>(ctrl))
            fps->setMouseCaptured(true);
        setCursor(Qt::BlankCursor);
        grabMouse();
    }
    QOpenGLWidget::mousePressEvent(event);
}

void OGLWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (m_inputHandler) {
        m_inputHandler->mouseReleaseEvent(event);
        if (event->button() == Qt::LeftButton) {
            auto ctrl = m_inputHandler->controller();
            if (auto fps = std::dynamic_pointer_cast<FpsCameraController>(ctrl))
                fps->setMouseCaptured(false);
            setCursor(Qt::ArrowCursor);
            releaseMouse();
        }
    }
    QOpenGLWidget::mouseReleaseEvent(event);
}

void OGLWidget::mouseMoveEvent(QMouseEvent *event) {
    if (m_inputHandler)
        m_inputHandler->mouseMoveEvent(event);
    QOpenGLWidget::mouseMoveEvent(event);
}

void OGLWidget::wheelEvent(QWheelEvent *event) {
    if (m_inputHandler)
        m_inputHandler->wheelEvent(event);
    QOpenGLWidget::wheelEvent(event);
}

void OGLWidget::keyPressEvent(QKeyEvent *event) {
    if (m_inputHandler) {
        m_inputHandler->keyPressEvent(event);
        if (event->key() == Qt::Key_Escape) {
            if (auto fps = std::dynamic_pointer_cast<FpsCameraController>(m_inputHandler->controller()))
                fps->setMouseCaptured(false);
            setCursor(Qt::ArrowCursor);
            releaseMouse();
        }
        if (event->key() == Qt::Key_L) {
            if (m_renderer) {
                m_renderer->options().lighting = !m_renderer->options().lighting;
            }
        }
        if (event->key() == Qt::Key_F) {
            if (m_renderer) {
                m_renderer->options().wireframe = !m_renderer->options().wireframe;
            }
        }
    }
    QOpenGLWidget::keyPressEvent(event);
}

void OGLWidget::keyReleaseEvent(QKeyEvent *event) {
    if (m_inputHandler)
        m_inputHandler->keyReleaseEvent(event);
    QOpenGLWidget::keyReleaseEvent(event);
}
