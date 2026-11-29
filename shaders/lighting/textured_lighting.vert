#version 330 core

layout (location = 0) in vec3 position;
layout (location = 2) in vec3 normal;
layout (location = 3) in vec2 uv;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 worldPosition;
out vec3 worldNormal;
out vec2 texCoord;

vec3 transformNormalToWorld(vec3 modelNormal)
{
    // Inverse transpose preserves perpendicular normals under non-uniform scaling.
    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
    return normalMatrix * modelNormal;
}

void main(void)
{
    vec4 world = modelMatrix * vec4(position, 1.0);
    worldPosition = world.xyz / world.w;

    worldNormal = transformNormalToWorld(normal);

    texCoord = uv;
    gl_Position = projectionMatrix * viewMatrix * world;
}
