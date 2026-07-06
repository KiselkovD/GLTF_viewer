/**
 * @file ShaderUniforms.h
 * @brief Имена uniform-переменных и атрибутов шейдеров (константы для удобства).
 */

#ifndef RENDER_SHADERUNIFORMS_H
#define RENDER_SHADERUNIFORMS_H

namespace ShaderUniforms {
    // Матрицы
    inline constexpr const char* ModelMatrix = "model";
    inline constexpr const char* ViewMatrix = "view";
    inline constexpr const char* ProjectionMatrix = "projection";
    inline constexpr const char* NormalMatrix = "normalMatrix";

    // Камера и свет
    inline constexpr const char* ViewPos = "viewPos";
    inline constexpr const char* LightPos = "lightPos";

    // Материал
    inline constexpr const char* ObjectColor = "objectColor";
    inline constexpr const char* UseTexture = "useTexture";
    inline constexpr const char* TextureSampler = "textureSampler";

    // Опции
    inline constexpr const char* UseLighting = "useLighting";
}

namespace ShaderAttributes {
    inline constexpr const char* Position = "aPos";
    inline constexpr const char* Normal = "aNormal";
    inline constexpr const char* TexCoord = "aTexCoord";
}

#endif // RENDER_SHADERUNIFORMS_H
