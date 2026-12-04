#version 330 core
in vec3 ourColor;
in vec3 Normal;
out vec4 FragColor;

void main() {
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(vec3(0.5, 1.0, 0.3)); // направление НА свет
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 result = ourColor * (0.1 + diff); // 0.1 — ambient, чтобы тени не были чёрными
    FragColor = vec4(result, 1.0);
}
