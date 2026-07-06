#include "ShaderProgram.h"
#include <QDebug>

ShaderProgram::ShaderProgram() {}
ShaderProgram::~ShaderProgram() {}

bool ShaderProgram::loadFromSource(const QString& vertexSource, const QString& fragmentSource) {
    if (!m_program.addShaderFromSourceCode(QOpenGLShader::Vertex, vertexSource)) {
        qWarning() << "Vertex shader error:" << m_program.log();
        return false;
    }
    if (!m_program.addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentSource)) {
        qWarning() << "Fragment shader error:" << m_program.log();
        return false;
    }
    if (!m_program.link()) {
        qWarning() << "Shader link error:" << m_program.log();
        return false;
    }
    return true;
}
void ShaderProgram::bind() { m_program.bind(); }
void ShaderProgram::release() { m_program.release(); }
bool ShaderProgram::isLinked() const { return m_program.isLinked(); }

void ShaderProgram::setUniform(const QString& name, int value) { m_program.setUniformValue(name.toUtf8().constData(), value); }
void ShaderProgram::setUniform(const QString& name, float value) { m_program.setUniformValue(name.toUtf8().constData(), value); }
void ShaderProgram::setUniform(const QString& name, const QVector3D& value) { m_program.setUniformValue(name.toUtf8().constData(), value); }
void ShaderProgram::setUniform(const QString& name, const QMatrix4x4& value) { m_program.setUniformValue(name.toUtf8().constData(), value); }
void ShaderProgram::setUniform(const QString& name, const QMatrix3x3& value) {
    m_program.setUniformValue(name.toUtf8().constData(), value);
}

int ShaderProgram::attributeLocation(const QString& name) const { return m_program.attributeLocation(name.toUtf8().constData()); }
void ShaderProgram::enableAttributeArray(int location) { m_program.enableAttributeArray(location); }
void ShaderProgram::setAttributeBuffer(int location, int type, int offset, int tupleSize, int stride) {
    m_program.setAttributeBuffer(location, type, offset, tupleSize, stride);
}
