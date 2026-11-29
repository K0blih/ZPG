#pragma once

#include <glm/vec3.hpp>
#include <vector>

class ILightObserver;

enum class LightType { Point = 0, Directional = 1, Spot = 2 };

struct LightData {
    LightType type = LightType::Point;
    glm::vec3 position{ 0.0f };
    glm::vec3 color{ 1.0f };
    glm::vec3 direction{ 0.0f, -1.0f, 0.0f };
    glm::vec3 attenuation{ 1.0f, 0.09f, 0.032f };
    bool enabled = true;
};

class Light {
public:
    Light(int index, LightType type);

    Light(const Light&) = delete;
    Light& operator=(const Light&) = delete;

    void subscribe(ILightObserver& observer);
    void unsubscribe(ILightObserver& observer);

    void setPosition(const glm::vec3& value);
    void setColor(const glm::vec3& value);
    void setAttenuation(float constant, float linear, float quadratic);
    void setDirection(const glm::vec3& value);
    void toggle();

private:
    void notify();

    int index;
    LightData data;

    std::vector<ILightObserver*> observers;
};