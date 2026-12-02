#version 330 core

layout (location = 0) in vec3 position;
layout (location = 2) in vec3 normal;
layout (location = 4) in mat4 instanceMatrix;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform float useVertexColor;
uniform vec3 objectColor;

out vec3 vertexColor;
out vec3 worldNormal;

void main(void)
{
    vertexColor = objectColor;
    if (useVertexColor > 0.5) {
        if (gl_VertexID > 36443) {
            vertexColor = vec3(0.12, 0.60, 0.08);
        }
        else {
            vertexColor = vec3(0.35, 0.18, 0.07);
        }
    }

    mat4 model = modelMatrix * instanceMatrix;
    mat3 normalMatrix = transpose(inverse(mat3(model)));
    worldNormal = normalMatrix * normal;

    gl_Position = projectionMatrix * viewMatrix * model * vec4(position, 1.0);
}
