#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform vec3 objectColor;
uniform sampler2D textureSampler;
uniform bool useTexture;

#ifdef ENABLE_LIGHTING
uniform vec3 lightPos;
uniform vec3 viewPos;
#endif

out vec4 FragColor;

void main() {
    // Базовый цвет: либо из текстуры, либо из uniform.
    vec3 baseColor = objectColor;
    if (useTexture) {
        baseColor = texture(textureSampler, TexCoord).rgb;
    }

#ifdef ENABLE_LIGHTING
    // Модель освещения Phong с одним точечным источником.
    vec3 lightColor = vec3(1.0, 1.0, 1.0);
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);

    vec3 ambient = 0.65 * lightColor;
    vec3 diffuse = diff * lightColor * 0.3;

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 8);
    vec3 specular = spec * lightColor * 0.3;

    baseColor = (ambient + diffuse + specular) * baseColor;
#endif

    FragColor = vec4(baseColor, 1.0);
}
