/**
 * @file ShaderProgram.h
 * @brief Обёртка над QOpenGLShaderProgram с удобными методами установки uniform.
 */

#ifndef RENDER_SHADERPROGRAM_H
#define RENDER_SHADERPROGRAM_H

#include <QOpenGLShaderProgram>
#include <QMatrix4x4>

/**
 * @class ShaderProgram
 * @brief Упрощает загрузку, компиляцию и использование шейдерной программы.
 */
class ShaderProgram {
public:
    ShaderProgram();
    ~ShaderProgram();

    /**
     * @brief Загружает и компилирует шейдеры из исходного кода.
     * @param vertexSource   Код вершинного шейдера.
     * @param fragmentSource Код фрагментного шейдера.
     * @return true в случае успеха.
     */
    bool loadFromSource(const QString& vertexSource, const QString& fragmentSource);

    void bind();
    void release();
    bool isLinked() const;

    /** Установка uniform-переменных разных типов. */
    void setUniform(const QString& name, int value);
    void setUniform(const QString& name, float value);
    void setUniform(const QString& name, const QVector3D& value);
    void setUniform(const QString& name, const QMatrix4x4& value);
    void setUniform(const QString& name, const QMatrix3x3& value);

    /** Методы для работы с атрибутами вершин. */
    int attributeLocation(const QString& name) const;
    void enableAttributeArray(int location);
    void setAttributeBuffer(int location, int type, int offset, int tupleSize, int stride);

private:
    QOpenGLShaderProgram m_program;
};

#endif // RENDER_SHADERPROGRAM_H
