#version 330 core

// Входные атрибуты
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

// Uniform-матрицы
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix;

// Выходные данные для фрагментного шейдера
out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;

void main() {
    // Позиция вершины в мировом пространстве
    FragPos = vec3(model * vec4(aPos, 1.0));
    // Нормаль преобразуем через матрицу нормалей (без учёта трансляции)
    Normal = normalMatrix * aNormal;
    TexCoord = aTexCoord;
    // Итоговая позиция в clip space
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
