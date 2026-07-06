/**
 * @file Camera.h
 * @brief Класс камеры с поддержкой перспективной проекции, frustum-плоскостей и кэширования.
 */

#ifndef CORE_CAMERA_H
#define CORE_CAMERA_H

#include <QVector3D>
#include <QMatrix4x4>
#include <QtMath>
#include <array>

/**
 * @class Camera
 * @brief Управляет положением, ориентацией, проекцией и вычислением frustum-плоскостей.
 *
 * @details Использует углы Эйлера (yaw, pitch) для ориентации. Поддерживает ленивое
 *          обновление матриц и кэширование frustum-плоскостей для ускорения culling.
 */
class Camera {
public:
    Camera();
    ~Camera();

    /** @brief Устанавливает позицию камеры. */
    void setPosition(const QVector3D& pos);

    /** @brief Устанавливает ориентацию (yaw, pitch) в градусах. */
    void setRotation(float yaw, float pitch);

    /**
     * @brief Задаёт параметры проекции.
     * @param fov Вертикальное поле зрения в градусах.
     * @param aspect Соотношение сторон (width/height).
     * @param nearPlane Ближняя плоскость отсечения.
     * @param farPlane Дальняя плоскость отсечения.
     */
    void setProjection(double fov, double aspect, double nearPlane, double farPlane);

    /** @brief Устанавливает размер окна (обновляет aspect ratio). */
    void setWinSize(int width, int height);

    /** @brief Сбрасывает ориентацию (yaw=0, pitch=0). */
    void init();

    /** @brief Поворачивает камеру на заданные углы (относительно текущей ориентации). */
    void rotate(float deltaYaw, float deltaPitch);

    /** @brief Перемещает камеру вперёд/назад. */
    void moveForward(float distance);

    /** @brief Перемещает камеру вправо/влево. */
    void moveRight(float distance);

    /** @brief Перемещает камеру вверх/вниз (в мировых координатах). */
    void moveUp(float distance);

    /** @brief Изменяет FOV (зум). */
    void zoom(int delta);

    /** @brief Направляет камеру на указанную точку. */
    void lookAt(const QVector3D& target);

    /** @brief Возвращает матрицу вида (кэшируется). */
    QMatrix4x4 viewMatrix() const;

    /** @brief Возвращает матрицу проекции. */
    QMatrix4x4 projectionMatrix() const;

    /** @brief Геттеры для позиции и направлений. */
    QVector3D position() const { return m_pos; }
    QVector3D forward() const;
    QVector3D right() const;
    QVector3D up() const;

    /**
     * @brief Возвращает 6 плоскостей frustum в пространстве вида.
     * @details Плоскости хранятся в виде (A, B, C, D), где Ax+By+Cz+D=0.
     *          Результат кэшируется и пересчитывается только при изменении параметров камеры.
     */
    std::array<QVector4D, 6> getFrustumPlanes() const;

    /** @brief Помечает frustum как грязный (требующий пересчёта). */
    void markFrustumDirty() { m_frustumDirty = true; }

private:
    /** @brief Обновляет матрицу вида, если она грязная. */
    void updateViewMatrix() const;

    QVector3D m_pos;
    QVector3D m_up;   // всегда (0,1,0) — фиксированный верх

    double m_fov;
    double m_aspect;
    double m_near;
    double m_far;
    int m_winWidth;
    int m_winHeight;

    float m_yaw;
    float m_pitch;

    mutable QMatrix4x4 m_viewMatrix;
    mutable bool m_viewDirty;

    mutable std::array<QVector4D, 6> m_cachedPlanes;
    mutable bool m_frustumDirty;
};

#endif // CORE_CAMERA_H
