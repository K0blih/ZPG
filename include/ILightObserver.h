#pragma once

#include <glm/vec3.hpp>

struct LightData;

class ILightObserver {
public:
    virtual ~ILightObserver() = default;

    virtual void onLightChanged(int index, const LightData& light) = 0;
};