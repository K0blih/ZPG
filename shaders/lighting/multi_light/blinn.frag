#version 330 core

in vec3 worldPosition;
in vec3 vertexColor;
in vec3 worldNormal;

uniform vec3 cameraPosition;
const int MAX_LIGHTS = 10;
const int DIRECTIONAL = 1;
const int SPOT = 2;
const float SPOT_INNER_COS = cos(radians(8.0));
const float SPOT_OUTER_COS = cos(radians(16.0));

struct Light {
    int type;
    vec3 position;
    vec3 color;
    vec3 direction;
    vec3 attenuation;
};

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights;
uniform vec3 objectColor = vec3(0.385, 0.647, 0.812);

uniform float ambientStrength = 0.08;
uniform float specularStrength = 0.5;
uniform float shininess = 128.0;
uniform float useVertexColor = 0.0;

out vec4 out_Color;

float sampleLight(Light light, vec3 surfacePosition, out vec3 lightDirection)
{
    // lightDirection points from the surface to the light.
    if (light.type == DIRECTIONAL) {
        lightDirection = normalize(-light.direction);
        return 1.0;
    }

    vec3 offset = light.position - surfacePosition;
    float distanceToLight = length(offset);
    lightDirection = offset / max(distanceToLight, 0.0001);

    float coneWeight = 1.0;
    if (light.type == SPOT) {
        // Compare the beam direction with the direction from the light to this fragment.
        float alignment = dot(normalize(light.direction), -lightDirection);
        coneWeight = clamp((alignment - SPOT_OUTER_COS) / (SPOT_INNER_COS - SPOT_OUTER_COS), 0.0, 1.0);
    }

    vec3 a = light.attenuation;
    float denominator = a.x + a.y * distanceToLight + a.z * distanceToLight * distanceToLight;
    return coneWeight * min(1.0, 1.0 / denominator);
}

vec3 getSurfaceColor()
{
    if (useVertexColor > 0.5)
    {
        return vertexColor;
    }

    return objectColor;
}

vec3 calculateAmbient(vec3 surfaceColor)
{
    return ambientStrength * surfaceColor;
}

float calculateSpecularFactor(vec3 normal, vec3 lightDirection, vec3 viewDirection, float diffuseFactor)
{
    // A surface facing away from the light receives no specular highlight.
    if (diffuseFactor <= 0.0)
    {
        return 0.0;
    }

    vec3 halfway = lightDirection + viewDirection;

    // Opposite light and view directions have no valid halfway direction.
    if (dot(halfway, halfway) <= 0.000001)
    {
        return 0.0;
    }

    vec3 halfwayDirection = normalize(halfway);
    return pow(max(dot(normal, halfwayDirection), 0.0), shininess);
}

void main(void)
{
    vec3 normal = normalize(worldNormal);
    vec3 viewDirection = normalize(cameraPosition - worldPosition);
    vec3 surfaceColor = getSurfaceColor();
    vec3 result = calculateAmbient(surfaceColor);

    for (int i = 0; i < numberOfLights; ++i) {
        vec3 lightDirection;
        float weight = sampleLight(lights[i], worldPosition, lightDirection);
        if (weight == 0.0) {
            continue;
        }

        float diffuseFactor = max(dot(normal, lightDirection), 0.0);
        float specularFactor = calculateSpecularFactor(normal, lightDirection, viewDirection, diffuseFactor);
        vec3 diffuse = diffuseFactor * surfaceColor;
        vec3 specular = vec3(specularStrength * specularFactor);
        result += weight * lights[i].color * (diffuse + specular);
    }

    out_Color = vec4(result, 1.0);
}
