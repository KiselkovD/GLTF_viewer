#ifndef INPUT_ICAMERACONTROLLER_H
#define INPUT_ICAMERACONTROLLER_H

#include <QMouseEvent>
#include <QKeyEvent>
#include "core/Camera.h"

class ICameraController {
public:
    virtual ~ICameraController() = default;
    virtual void update(float deltaTime, Camera& camera) = 0;
    virtual void handleMouseMove(int dx, int dy, Camera& camera) = 0;
    virtual void handleMousePress(QMouseEvent* event, Camera& camera) = 0;
    virtual void handleMouseRelease(QMouseEvent* event, Camera& camera) = 0;
    virtual void handleKeyPress(QKeyEvent* event) = 0;
    virtual void handleKeyRelease(QKeyEvent* event) = 0;
    virtual void handleWheel(int delta, Camera& camera) = 0;
};

#endif // INPUT_ICAMERACONTROLLER_H
